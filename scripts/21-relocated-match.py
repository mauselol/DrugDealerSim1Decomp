#!/usr/bin/env python3
"""
21-relocated-match.py - RELOCATED BYTE MATCH checker for DDS1.

Why this exists
---------------
An unlinked COFF ``.obj`` produced by ``cl /c`` carries 0 (or a section-relative
addend) in every rip-relative disp32 / rel32 field, plus a COFF relocation
describing how the linker must fix that field.  Such a candidate can therefore
never byte-match the linked game image, even when the code is exactly right:
the final displacement only exists once the function and its target both have
virtual addresses.

This checker performs that final step *formally*, using the original image as
the oracle for the target addresses:

1.  Original bytes (from the pristine exe copy, mapped VA -> file offset
    through the PE sections) are disassembled with Capstone.  For every
    instruction with a rip-relative memory operand, or a rel32
    branch/call, the ORIGINAL target VA is computed:
        rip-relative :  target = insn_addr + insn_len + disp32
        rel32 branch :  target = insn_addr + insn_len + disp32   (== imm operand)
2.  The candidate ``.obj`` is parsed as COFF: ``.text*`` sections are
    concatenated in section-header order (``.text$mn`` is the normal case;
    ``.text$x`` funclets / further ``.text*`` contributions are handled by a
    symbol-aware window, see below), and its relocations are read.
3.  Candidate and original instruction streams are aligned into
    correspondence: normalised instruction shapes are mnemonic + operand
    kinds/registers/memory-base with rip disp32 and branch targets
    normalised away and everything else (including non-relocatable
    immediates) exact.  Equal instruction counts align by index (a shape
    difference, e.g. a wrong immediate, is then a byte mismatch to report,
    not a reason to abandon patching); unequal counts use a
    SequenceMatcher alignment on the same shape tokens.  A candidate
    relocation whose aligned original instruction has no rip/rel32 target
    is left unpatched, forces a MISMATCH verdict, and is reported.  Only
    fields that carry a COFF relocation are ever patched.
4.  For each candidate ``IMAGE_REL_AMD64_REL32``-family relocation
    (types 0x0004..0x0009, REL32 / REL32_1..REL32_5) inside the function
    window, the displacement is recomputed so the relocation resolves to the
    ORIGINAL target VA under the assumption the candidate function sits at
    the original function VA:

        patched_disp32 = target_va - (func_va + cand_insn_off + cand_insn_len)

    The relocation offset in COFF is relative to the START of the field
    (``VirtualAddress`` = offset from the beginning of its section), never
    to the instruction.  The in-place addend is the int32 already stored in
    the field (MSVC x64 emits 0 for an external symbol, or a section offset
    for a section-relative symbol).  Linker semantics (Microsoft PE spec,
    "Type Indicators" for x64): REL32 is relative to the byte following the
    4-byte field (field+4), REL32_1 to field+5, ..., REL32_5 to field+9,
    i.e. base = field_addr + (type value).  For a plain REL32 at the end of
    an instruction that is the familiar "-4 relative to the field / 0
    relative to instruction end" addend; for e.g.
    ``mov byte [rip+disp32], 0`` MSVC emits REL32_1 because one immediate
    byte follows the field.  This checker verifies
    ``type_bias == insn_end - field_offset`` (unless
    ``--force-direct-patch``), so the direct patch below is exactly what a
    linker applying that relocation to the original target would produce.
5.  ALL bytes of the patched candidate window are compared with the
    original.  Verdict ``RELOCATED_MATCH`` iff byte-identical.

Multiple ``.text*`` sections
----------------------------
Sections named ``.text*`` are concatenated in header order, each section
keeping its own base in that concatenation, so a relocation's window offset
is ``section_base + reloc.VirtualAddress``.  A single function may span a
section boundary in that concatenation.  Conversely MSVC also places
*separate* code in other ``.text*`` sections (e.g. a catch funclet in
``.text$x``), which is not part of the target function.  The function
window is therefore chosen as follows: if the concatenation is exactly
``size`` bytes it is used whole; otherwise a defined function symbol in a
``.text*`` section (preferring an exact fit to the next symbol / section
end, then an external symbol, then ``.text$mn``) selects the window, and
``--symbol`` / ``--func-offset`` override that choice.  Ambiguity is an
error, not a guess.

Usage
-----
    python 21-relocated-match.py <exe> <addr> <size> <candidate.obj>
                               [--symbol NAME] [--func-offset N]
                               [--force-direct-patch] [--no-hex]
                               [--patched-out FILE] [--json FILE]

    python 21-relocated-match.py ^
        C:\\dds-root\\dds-decomp\\work\\exe-copy\\DrugDealerSimulator-Win64-Shipping.exe ^
        0x14004a4b0 8 candidate.obj

Exit codes: 0 = RELOCATED_MATCH, 1 = RELOCATED_MISMATCH (first diff reported),
            2 = UNCHECKABLE / usage / IO error (no verdict claimed).
Requires: Python 3.10+, capstone 5.x.  No pefile dependency.
Read-only: the exe copy and the candidate .obj are never modified.
"""
import argparse
import difflib
import hashlib
import json
import struct
import sys
from pathlib import Path

# --------------------------------------------------------------------------
# constants

MACHINE_AMD64 = 0x8664

RELOC_NAMES = {
    0x0000: "ABSOLUTE",
    0x0001: "ADDR64",
    0x0002: "ADDR32",
    0x0003: "ADDR32NB",
    0x0004: "REL32",
    0x0005: "REL32_1",
    0x0006: "REL32_2",
    0x0007: "REL32_3",
    0x0008: "REL32_4",
    0x0009: "REL32_5",
    0x000A: "SECTION",
    0x000B: "SECREL",
    0x000C: "SECREL7",
    0x000D: "TOKEN",
    0x000E: "SREL32",
    0x000F: "PAIR",
    0x0010: "SSPAN32",
}
# REL32 family: patched by this checker.  Bias = type value (see docstring):
# REL32 -> field+4 (byte following the relocation), REL32_n -> field+4+n.
REL32_FAMILY = frozenset(range(0x0004, 0x000A))

IMAGE_SCN_LNK_NRELOC_OVFL = 0x01000000


class Uncheckable(Exception):
    """Raised when no formal verdict can be claimed (exit 2)."""


# --------------------------------------------------------------------------
# PE image (original exe)

class PeImage:
    def __init__(self, path: Path):
        self.path = path
        self.data = path.read_bytes()
        self.sha256 = hashlib.sha256(self.data).hexdigest()
        d = self.data
        if len(d) < 0x40 or d[:2] != b"MZ":
            raise Uncheckable(f"{path}: not a PE image (no MZ header)")
        pe_off = struct.unpack_from("<I", d, 0x3C)[0]
        if d[pe_off:pe_off + 4] != b"PE\x00\x00":
            raise Uncheckable(f"{path}: no PE signature at 0x{pe_off:x}")
        machine, nsec, _td, _sym, _nsym, optsz, _ch = struct.unpack_from(
            "<HHIIIHH", d, pe_off + 4)
        if machine != MACHINE_AMD64:
            raise Uncheckable(f"{path}: machine 0x{machine:04x} is not AMD64 (0x8664)")
        opt_off = pe_off + 24
        magic = struct.unpack_from("<H", d, opt_off)[0]
        if magic != 0x20B:
            raise Uncheckable(f"{path}: optional-header magic 0x{magic:x} is not PE32+ (0x20b)")
        self.imagebase = struct.unpack_from("<Q", d, opt_off + 24)[0]
        self.sections = []  # (name, vaddr_rva, vsize, raw_ptr, raw_size)
        soff = opt_off + optsz
        for i in range(nsec):
            o = soff + i * 40
            name = d[o:o + 8].rstrip(b"\x00").decode(errors="replace")
            vsize, vaddr, rsize, raddr = struct.unpack_from("<IIII", d, o + 8)
            self.sections.append((name, vaddr, vsize, raddr, rsize))

    def bytes_at_va(self, va: int, size: int) -> bytes:
        rva = va - self.imagebase
        for name, vaddr, vsize, raddr, rsize in self.sections:
            if vaddr <= rva < vaddr + max(vsize, rsize):
                delta = rva - vaddr
                if delta + size > rsize:
                    raise Uncheckable(
                        f"VA 0x{va:x} size {size} crosses end of raw data in "
                        f"section {name!r} (raw size 0x{rsize:x})")
                return self.data[raddr + delta:raddr + delta + size]
        raise Uncheckable(f"VA 0x{va:x} (RVA 0x{rva:x}) not in any PE section")


# --------------------------------------------------------------------------
# COFF object (candidate)

class CoffObject:
    def __init__(self, path: Path):
        self.path = path
        d = path.read_bytes()
        self.data = d
        if len(d) < 20:
            raise Uncheckable(f"{path}: too small for a COFF header")
        machine, nsec, _td, symptr, nsym, optsz, _ch = struct.unpack_from(
            "<HHIIIHH", d, 0)
        self.machine = machine
        if machine != MACHINE_AMD64:
            raise Uncheckable(f"{path}: machine 0x{machine:04x} is not AMD64 (0x8664)")
        if optsz not in (0,):
            # Object files normally have no optional header; tolerate a
            # nonzero size by skipping it (still COFF-layout compatible).
            pass

        # String table: immediately follows the symbol table; first u32 is
        # its total size including the size field itself.
        self._strtab_off = symptr + nsym * 18 if symptr else 0
        self._strtab_size = 0
        if symptr and self._strtab_off + 4 <= len(d):
            self._strtab_size = struct.unpack_from("<I", d, self._strtab_off)[0]

        self.symbols = self._parse_symbols(symptr, nsym)  # slot -> dict
        self.sections = []
        soff = 20 + optsz
        for i in range(nsec):
            o = soff + i * 40
            if o + 40 > len(d):
                raise Uncheckable(f"{path}: section header {i} out of bounds")
            raw_name = d[o:o + 8]
            name = self._section_name(raw_name)
            vsize, vaddr, rsize, raddr, preloc, _pln, nrel, _nln, chars = \
                struct.unpack_from("<IIIIIIHHI", d, o + 8)
            raw = d[raddr:raddr + rsize] if rsize else b""
            if rsize and len(raw) != rsize:
                raise Uncheckable(f"{path}: section {name!r} raw data truncated")
            relocs = []
            count = nrel
            if preloc and count:
                if chars & IMAGE_SCN_LNK_NRELOC_OVFL and count == 0xFFFF:
                    # Extended relocation count: u32 VirtualAddress of the
                    # first relocation entry holds the real count.
                    count = struct.unpack_from("<I", d, preloc)[0]
                for j in range(count):
                    ro = preloc + j * 10
                    if ro + 10 > len(d):
                        raise Uncheckable(
                            f"{path}: relocation {j} of section {name!r} out of bounds")
                    rva_off, sym_idx, rtype = struct.unpack_from("<IIH", d, ro)
                    relocs.append({
                        "section_index": i + 1,
                        "section_name": name,
                        "va_off": rva_off,        # offset from section start == field start
                        "sym_idx": sym_idx,
                        "type": rtype,
                    })
            self.sections.append({
                "index": i + 1,
                "name": name,
                "raw": raw,
                "relocs": relocs,
                "chars": chars,
            })

    def _strtab_string(self, off: int) -> str:
        if not self._strtab_off or off >= self._strtab_size:
            return ""
        start = self._strtab_off + off
        end = self.data.find(b"\x00", start, self._strtab_off + self._strtab_size)
        if end < 0:
            end = self._strtab_off + self._strtab_size
        return self.data[start:end].decode(errors="replace")

    def _section_name(self, raw8: bytes) -> str:
        if raw8[:1] == b"/" and raw8[1:2].isdigit():
            try:
                off = int(raw8[1:].rstrip(b"\x00").decode())
                s = self._strtab_string(off)
                if s:
                    return s
            except ValueError:
                pass
        return raw8.rstrip(b"\x00").decode(errors="replace")

    def _symbol_name(self, raw8: bytes) -> str:
        if raw8[:4] == b"\x00\x00\x00\x00":
            off = struct.unpack_from("<I", raw8, 4)[0]
            return self._strtab_string(off)
        return raw8.rstrip(b"\x00").decode(errors="replace")

    def _parse_symbols(self, symptr: int, nsym: int) -> dict:
        symbols = {}
        d = self.data
        if not symptr:
            return symbols
        slot = 0
        while slot < nsym:
            o = symptr + slot * 18
            if o + 18 > len(d):
                break
            name = self._symbol_name(d[o:o + 8])
            value, secnum, typ, sclass, naux = struct.unpack_from(
                "<IhHBB", d, o + 8)
            symbols[slot] = {
                "slot": slot,
                "name": name,
                "value": value,
                "section": secnum,      # 1-based; 0=undef, -1=abs, -2=debug
                "type": typ,
                "storage_class": sclass,
                "naux": naux,
            }
            slot += 1 + naux           # aux records occupy symbol slots too
        return symbols

    def text_sections(self):
        """(.text* sections in header order, each with its concat base)."""
        out = []
        base = 0
        for sec in self.sections:
            if sec["name"].startswith(".text"):
                entry = dict(sec)
                entry["concat_base"] = base
                out.append(entry)
                base += len(sec["raw"])
        return out

    def defined_function_symbols(self, text_secs):
        """Defined function symbols (DT_FCN) located in a .text* section."""
        by_index = {s["index"]: s for s in text_secs}
        out = []
        for sym in self.symbols.values():
            if sym["section"] not in by_index:
                continue
            if sym["storage_class"] not in (2, 3):   # EXTERNAL, STATIC
                continue
            if ((sym["type"] >> 4) & 0xF) != 2:      # DT_FCN (complex type
                continue                              #  in high nibble:
                                                    #  MSVC function = 0x20)
            sec = by_index[sym["section"]]
            out.append({
                **sym,
                "section_name": sec["name"],
                "concat_start": sec["concat_base"] + sym["value"],
            })
        return out


def choose_window(obj: CoffObject, size: int, symbol_arg, offset_arg,
                  text_secs):
    """Return (window_bytes, window_start_in_concat, source_description)."""
    concat = b"".join(s["raw"] for s in text_secs)
    if offset_arg is not None:
        start = offset_arg
        if start < 0 or start + size > len(concat):
            raise Uncheckable(
                f"--func-offset {start} + size {size} outside concatenated "
                f".text* ({len(concat)} bytes)")
        return concat[start:start + size], start, "--func-offset"

    funcs = obj.defined_function_symbols(text_secs)
    if symbol_arg:
        hits = [f for f in funcs
                if f["name"] == symbol_arg or symbol_arg in f["name"]]
        if not hits:
            raise Uncheckable(
                f"--symbol {symbol_arg!r}: no defined function symbol in a "
                f".text* section matches (symbols present: "
                f"{[f['name'] for f in funcs]})")
        if len(hits) > 1:
            raise Uncheckable(
                f"--symbol {symbol_arg!r} is ambiguous: "
                f"{[(h['name'], h['concat_start']) for h in hits]}")
        start = hits[0]["concat_start"]
        if start + size > len(concat):
            raise Uncheckable(
                f"symbol {hits[0]['name']!r} at concat offset {start} + size "
                f"{size} outside concatenated .text* ({len(concat)} bytes)")
        return concat[start:start + size], start, f"--symbol {hits[0]['name']!r}"

    if len(concat) == size:
        return concat, 0, "concatenated .text* (total == size)"

    # Total differs: a defined function symbol must select the window.
    starts_sorted = sorted(f["concat_start"] for f in funcs)
    sec_ends = sorted([s["concat_base"] + len(s["raw"]) for s in text_secs]
                      + starts_sorted)
    cands = []
    for f in funcs:
        start = f["concat_start"]
        if start + size > len(concat):
            continue
        end = start + size
        exact_fit = end in sec_ends or any(
            s > start and s == end for s in starts_sorted)
        cands.append((f, exact_fit))
    if cands:
        def rank(item):
            # NOTE: concat_start deliberately excluded: two symbols that
            # tie on (exact-fit, EXTERNAL, .text$mn) are genuinely
            # ambiguous and must not be silently resolved by order.
            f, exact = item
            return (not exact,
                    f["storage_class"] != 2,          # prefer EXTERNAL
                    f["section_name"] != ".text$mn")  # prefer .text$mn
        cands.sort(key=lambda c: (rank(c), c[0]["concat_start"]))
        best_rank = rank(cands[0])
        best = [c for c in cands if rank(c) == best_rank]
        if len(best) == 1:
            f = best[0][0]
            start = f["concat_start"]
            return (concat[start:start + size], start,
                    f"function symbol {f['name']!r} in {f['section_name']!r} "
                    f"(value 0x{f['value']:x})")
        raise Uncheckable(
            "ambiguous candidate window: several defined function symbols "
            "fit; pass --symbol or --func-offset. Candidates: "
            + ", ".join(f"{c[0]['name']!r}@{c[0]['concat_start']}"
                        for c in cands))

    if len(concat) > size:
        # No usable function symbol (e.g. stripped symbol table).  Fall
        # back to the start of the concatenation, but say so loudly.
        return (concat[:size], 0,
                "FALLBACK start of concatenated .text* (no function symbol; "
                "pass --symbol/--func-offset to be sure)")
    raise Uncheckable(
        f"concatenated .text* is {len(concat)} bytes, function size is "
        f"{size}: candidate is shorter than the original function")


# --------------------------------------------------------------------------
# Disassembly (capstone)

def make_disasm():
    try:
        from capstone import Cs, CS_ARCH_X86, CS_MODE_64
    except ImportError as e:
        raise Uncheckable(f"capstone is required but not importable: {e}")
    md = Cs(CS_ARCH_X86, CS_MODE_64)
    md.detail = True
    try:
        md.skipdata = True
    except Exception:
        pass
    return md


def reg_name(ins, reg):
    if not reg:
        return "-"
    return ins.reg_name(reg) or f"reg{reg}"


def is_jump_or_call(ins):
    from capstone import CS_GRP_CALL, CS_GRP_JUMP
    return bool(set(ins.groups) & {CS_GRP_JUMP, CS_GRP_CALL})


def branch_form(ins):
    """Return 'rel32', 'rel8', or None for a branch/call immediate operand."""
    b = bytes(ins.bytes)
    if not b:
        return None
    if b[0] in (0xE8, 0xE9):
        return "rel32"
    if len(b) >= 2 and b[0] == 0x0F and 0x80 <= b[1] <= 0x8F:
        return "rel32"
    if b[0] == 0xEB or 0x70 <= b[0] <= 0x7F or b[0] in (0xE0, 0xE1, 0xE2, 0xE3):
        return "rel8"
    return None


def insn_reloc_targets(ins, func_va):
    """Patchable original targets of one instruction.

    Returns list of dicts {kind, target_va, orig_disp32, field_rel_off}
    where kind is 'rip' or 'branch32'.  rel8 branches are internal and
    are never patched (they have no COFF relocation in x64 MSVC objects).
    """
    from capstone.x86 import X86_OP_IMM, X86_OP_MEM, X86_REG_RIP
    targets = []
    code = bytes(ins.bytes)
    for op in ins.operands:
        if op.type == X86_OP_MEM and op.mem.base == X86_REG_RIP:
            disp = op.mem.disp
            field_rel = None
            needle = struct.pack("<i", disp) if -0x80000000 <= disp <= 0x7FFFFFFF else None
            if needle is not None:
                hits = [i for i in range(0, len(code) - 3)
                        if code[i:i + 4] == needle]
                if len(hits) == 1:
                    field_rel = hits[0]
            targets.append({
                "kind": "rip",
                "target_va": ins.address + ins.size + disp,
                "orig_disp32": disp,
                "field_rel_off": field_rel,
            })
        elif op.type == X86_OP_IMM and is_jump_or_call(ins):
            form = branch_form(ins)
            target = op.imm
            if form == "rel32":
                disp = target - (ins.address + ins.size)
                targets.append({
                    "kind": "branch32",
                    "target_va": target,
                    "orig_disp32": disp,
                    "field_rel_off": ins.size - 4,
                })
            elif form == "rel8":
                pass  # internal short branch: no relocation, never patched
            else:
                # Unknown encoding for a branch immediate (e.g. prefixed
                # form).  Infer rel32 only if the last 4 bytes are exactly
                # the signed displacement to the target at instruction end.
                disp = target - (ins.address + ins.size)
                if ins.size >= 4 and -0x80000000 <= disp <= 0x7FFFFFFF \
                        and code[-4:] == struct.pack("<i", disp):
                    targets.append({
                        "kind": "branch32",
                        "target_va": target,
                        "orig_disp32": disp,
                        "field_rel_off": ins.size - 4,
                    })
                # else: not a rel32 form we can patch; byte compare decides.
    return targets


def insn_shape(ins):
    """Normalised shape token: relocatable displacements normalised away."""
    from capstone.x86 import X86_OP_IMM, X86_OP_MEM, X86_OP_REG, X86_REG_RIP
    if ins.mnemonic == ".byte":   # capstone skipdata pseudo-instruction
        return f"db:{bytes(ins.bytes).hex()}"
    parts = [ins.mnemonic]
    for op in ins.operands:
        if op.type == X86_OP_REG:
            parts.append(f"r{op.reg}")
        elif op.type == X86_OP_IMM:
            if is_jump_or_call(ins) and branch_form(ins) in ("rel32", "rel8"):
                parts.append("imm:REL")
            else:
                parts.append(f"imm:{op.imm}")
        elif op.type == X86_OP_MEM:
            m = op.mem
            disp = "RIP" if m.base == X86_REG_RIP else str(m.disp)
            parts.append(
                f"mem(sz={op.size},base={m.base},idx={m.index},"
                f"scale={m.scale},disp={disp},seg={m.segment})")
        else:
            parts.append(f"op{op.type}")
    return " ".join(parts)


def disassemble(md, code: bytes, base_va: int):
    insns = list(md.disasm(code, base_va))
    consumed = 0
    for ins in insns:
        consumed = (ins.address - base_va) + ins.size
    return insns, consumed


# --------------------------------------------------------------------------
# Main check

def run(args) -> int:
    exe_path = Path(args.exe)
    obj_path = Path(args.obj)
    func_va = int(args.addr, 0)
    size = int(args.size, 0)
    if size <= 0:
        raise Uncheckable("size must be positive")
    if not exe_path.exists():
        raise Uncheckable(f"exe not found: {exe_path}")
    if not obj_path.exists():
        raise Uncheckable(f"candidate .obj not found: {obj_path}")

    pe = PeImage(exe_path)
    orig = pe.bytes_at_va(func_va, size)

    obj = CoffObject(obj_path)
    text_secs = obj.text_sections()
    if not text_secs:
        raise Uncheckable(f"{obj_path}: no .text* section in candidate .obj")
    cand_window, win_start, win_source = choose_window(
        obj, size, args.symbol, args.func_offset, text_secs)
    if len(cand_window) != size:
        raise Uncheckable(
            f"candidate window is {len(cand_window)} bytes, expected {size}")

    # Relocations inside the window, with (absolute) in-place addends.
    win_relocs = []
    for sec in text_secs:
        for rel in sec["relocs"]:
            field_in_concat = sec["concat_base"] + rel["va_off"]
            field_in_window = field_in_concat - win_start
            if 0 <= field_in_window and field_in_window + 4 <= size + 0:
                if field_in_window + 4 > size:
                    continue
                sym = obj.symbols.get(rel["sym_idx"], {})
                addend = None
                raw_field = sec["raw"][rel["va_off"]:rel["va_off"] + 4]
                if len(raw_field) == 4:
                    addend = struct.unpack("<i", raw_field)[0]
                win_relocs.append({
                    **rel,
                    "field_in_window": field_in_window,
                    "addend_inplace": addend,
                    "symbol_name": sym.get("name", f"<slot {rel['sym_idx']}>"),
                    "symbol_section": sym.get("section"),
                    "symbol_value": sym.get("value"),
                })
    win_relocs.sort(key=lambda r: r["field_in_window"])

    md = make_disasm()
    orig_insns, orig_consumed = disassemble(md, orig, func_va)
    cand_insns, cand_consumed = disassemble(md, cand_window, func_va)

    orig_shapes = [insn_shape(i) for i in orig_insns]
    cand_shapes = [insn_shape(i) for i in cand_insns]
    orig_targets = [insn_reloc_targets(i, func_va) for i in orig_insns]

    # Alignment: cand index -> orig index.
    # Equal instruction counts align by index even when a shape differs
    # (e.g. a different immediate): that shape difference is exactly a
    # byte mismatch to be reported, not a reason to abandon patching the
    # relocatable field in the corresponding instruction.  Unequal counts
    # fall back to SequenceMatcher on the normalised shape tokens.
    alignment_mode = None
    cand_to_orig = {}
    shape_diff_insns = []
    if len(orig_insns) == len(cand_insns):
        cand_to_orig = {i: i for i in range(len(cand_insns))}
        shape_diff_insns = [i for i in range(len(cand_insns))
                            if orig_shapes[i] != cand_shapes[i]]
        if not shape_diff_insns:
            alignment_mode = "identity (counts equal, shapes identical)"
        else:
            alignment_mode = (
                f"index (counts equal {len(cand_insns)}; "
                f"{len(shape_diff_insns)} shape-differing insn(s) at "
                f"{shape_diff_insns}: relocatable fields still patch by "
                f"index, other differences are reported by byte compare)")
    else:
        sm = difflib.SequenceMatcher(a=orig_shapes, b=cand_shapes, autojunk=False)
        matched = 0
        for tag, i1, i2, j1, j2 in sm.get_opcodes():
            if tag == "equal":
                for k in range(i2 - i1):
                    cand_to_orig[j2 + k] = i1 + k
                    matched += 1
        alignment_mode = (f"sequence-matcher on shape tokens "
                          f"(matched {matched}/{len(cand_insns)} candidate "
                          f"insns, {matched}/{len(orig_insns)} original)")

    def insn_at_offset(insns, off):
        for idx, ins in enumerate(insns):
            start = ins.address - func_va
            if start <= off < start + ins.size:
                return idx, ins
        return None, None

    patched = bytearray(cand_window)
    patched_info = []
    unsupported = []        # hard failures: semantics we cannot apply -> UNCHECKABLE
    alignment_issues = []   # soft: no original target for a candidate reloc.
                            # The field is left unpatched, the verdict is
                            # forced to MISMATCH (encodings demonstrably
                            # differ), and byte compare reports the diff.
    for rel in win_relocs:
        rtype = rel["type"]
        tname = RELOC_NAMES.get(rtype, f"0x{rtype:x}")
        if rtype not in REL32_FAMILY:
            unsupported.append(
                f"field@win+0x{rel['field_in_window']:x} type {tname} "
                f"(0x{rtype:x}) in section {rel['section_name']!r} "
                f"sym {rel['symbol_name']!r}: only REL32 family "
                f"(0x0004-0x0009) is patched by this checker")
            continue
        field_off = rel["field_in_window"]
        cand_idx, cand_ins = insn_at_offset(cand_insns, field_off)
        if cand_ins is None or field_off + 4 > (cand_ins.address - func_va) + cand_ins.size:
            unsupported.append(
                f"REL32 field@win+0x{field_off:x} ({tname}, section "
                f"{rel['section_name']!r}) is not wholly inside one "
                f"candidate instruction")
            continue
        if cand_idx not in cand_to_orig:
            alignment_issues.append(
                f"REL32 field@win+0x{field_off:x} in candidate insn "
                f"#{cand_idx} ('{cand_ins.mnemonic} {cand_ins.op_str}') has "
                f"no aligned original instruction (alignment: {alignment_mode})")
            continue
        orig_idx = cand_to_orig[cand_idx]
        orig_ins = orig_insns[orig_idx]
        cands = orig_targets[orig_idx]
        if not cands:
            alignment_issues.append(
                f"REL32 field@win+0x{field_off:x} in insn #{cand_idx} maps "
                f"to original insn #{orig_idx} "
                f"('{orig_ins.mnemonic} {orig_ins.op_str}') which has no "
                f"rip-relative / rel32 target to patch to")
            continue
        if len(cands) > 1:
            # Disambiguate by the field's offset within the instruction.
            rel_off = field_off - (cand_ins.address - func_va)
            by_off = [c for c in cands if c["field_rel_off"] == rel_off]
            if len(by_off) != 1:
                alignment_issues.append(
                    f"insn #{orig_idx} has {len(cands)} relocatable targets "
                    f"and field offset {rel_off} does not select exactly one")
                continue
            cands = by_off
        tgt = cands[0]
        bias = rtype  # REL32:4 REL32_1:5 ... REL32_5:9 (byte following reloc + n)
        insn_end_minus_field = (cand_ins.address - func_va) + cand_ins.size - field_off
        if bias != insn_end_minus_field and not args.force_direct_patch:
            unsupported.append(
                f"field@win+0x{field_off:x} type {tname} bias {bias} != "
                f"insn_end-field {insn_end_minus_field} in candidate insn "
                f"#{cand_idx} ('{cand_ins.mnemonic} {cand_ins.op_str}'): "
                f"a linker applying this relocation would not land on the "
                f"instruction-end base (pass --force-direct-patch to patch "
                f"directly to the original target anyway)")
            continue
        cand_insn_end_va = cand_ins.address + cand_ins.size
        patched_disp = tgt["target_va"] - cand_insn_end_va
        if not -0x80000000 <= patched_disp <= 0x7FFFFFFF:
            unsupported.append(
                f"patched disp32 0x{patched_disp:x} to target "
                f"0x{tgt['target_va']:x} does not fit in int32")
            continue
        before = bytes(patched[field_off:field_off + 4])
        patched[field_off:field_off + 4] = struct.pack("<i", patched_disp)
        patched_info.append({
            "field_in_window": field_off,
            "field_in_section": rel["va_off"],
            "section": rel["section_name"],
            "type": tname,
            "type_value": rtype,
            "bias": bias,
            "symbol": rel["symbol_name"],
            "addend_inplace": rel["addend_inplace"],
            "cand_insn_index": cand_idx,
            "orig_insn_index": orig_idx,
            "cand_insn": f"{cand_ins.mnemonic} {cand_ins.op_str}".strip(),
            "orig_insn": f"{orig_ins.mnemonic} {orig_ins.op_str}".strip(),
            "kind": tgt["kind"],
            "target_va": tgt["target_va"],
            "orig_disp32": tgt["orig_disp32"],
            "patched_disp32": patched_disp,
            "raw_before": before.hex(),
            "raw_after": bytes(patched[field_off:field_off + 4]).hex(),
        })

    if unsupported:
        for u in unsupported:
            print(f"UNPATCHABLE: {u}")
        raise Uncheckable(
            f"{len(unsupported)} relocation(s) in the function window could "
            f"not be patched to the original targets; no verdict claimed "
            f"(patched {len(patched_info)} relocation(s) before failing)")

    patched_bytes = bytes(patched)
    match = (patched_bytes == orig) and not alignment_issues

    # First diff (if any), with containing instructions for context.
    first_diff = None
    diff_info = {}
    if not match:
        for i in range(size):
            if patched_bytes[i] != orig[i]:
                first_diff = i
                break
        if first_diff is None:
            # Bytes equal but a relocation had no original target: the
            # encodings paradoxically coincide.  Claim nothing.
            raise Uncheckable(
                "patched bytes equal the original yet a candidate "
                "relocation had no aligned original target "
                f"({alignment_issues}); refusing to claim a verdict")
        oi, oins = insn_at_offset(orig_insns, first_diff)
        ci, cins = insn_at_offset(cand_insns, first_diff)
        diff_info = {
            "offset": first_diff,
            "va": func_va + first_diff,
            "orig_byte": orig[first_diff],
            "patched_byte": patched_bytes[first_diff],
            "orig_insn_index": oi,
            "orig_insn": (f"{oins.mnemonic} {oins.op_str}".strip() if oins else None),
            "cand_insn_index": ci,
            "cand_insn": (f"{cins.mnemonic} {cins.op_str}".strip() if cins else None),
        }

    # ---- report -----------------------------------------------------------
    print("RELOCATED-MATCH CHECKER (21-relocated-match.py)")
    print(f"exe            : {exe_path}")
    print(f"exe sha256     : {pe.sha256}")
    print(f"imagebase      : 0x{pe.imagebase:x}")
    print(f"function       : VA 0x{func_va:x} size {size} (0x{size:x})")
    print(f"candidate .obj : {obj_path}")
    print(f"candidate secs : " + ", ".join(
        f"{s['name']}(raw=0x{len(s['raw']):x},base=0x{s['concat_base']:x})"
        for s in text_secs))
    print(f"window         : start=0x{win_start:x} in concatenated .text* "
          f"via {win_source}")
    print(f"disassembly    : orig {len(orig_insns)} insns "
          f"({orig_consumed}/{size} bytes consumed), "
          f"cand {len(cand_insns)} insns ({cand_consumed}/{size} bytes)")
    print(f"alignment      : {alignment_mode}")
    for i in shape_diff_insns:
        print(f"  shape-diff insn#{i}: orig={orig_shapes[i]!r} "
              f"cand={cand_shapes[i]!r}")
    for issue in alignment_issues:
        print(f"  ALIGNMENT-ISSUE (field left unpatched, verdict forced "
              f"to MISMATCH): {issue}")
    n_orig_relocs = sum(len(t) for t in orig_targets)
    print(f"relocations    : orig relocatable insn targets={n_orig_relocs}, "
          f"candidate relocs in window={len(win_relocs)}, "
          f"patched={len(patched_info)}")
    for k, pinfo in enumerate(patched_info):
        print(f"  rel#{k} [{pinfo['kind']}] sec={pinfo['section']} "
              f"field_sec=0x{pinfo['field_in_section']:x} "
              f"field_win=0x{pinfo['field_in_window']:x} "
              f"type={pinfo['type']}(0x{pinfo['type_value']:x},bias={pinfo['bias']}) "
              f"sym={pinfo['symbol']!r} addend_inplace={pinfo['addend_inplace']} "
              f"cand_insn#{pinfo['cand_insn_index']}={pinfo['cand_insn']!r} "
              f"orig_insn#{pinfo['orig_insn_index']}={pinfo['orig_insn']!r} "
              f"target=0x{pinfo['target_va']:x} "
              f"orig_disp32={pinfo['orig_disp32']:#x} "
              f"patched_disp32={pinfo['patched_disp32']:#x} "
              f"field {pinfo['raw_before']}->{pinfo['raw_after']}")
    if not args.no_hex:
        print(f"orig_hex       : {orig.hex()}")
        print(f"cand_raw_hex   : {cand_window.hex()}")
        print(f"cand_patched_hex: {patched_bytes.hex()}")
    else:
        print(f"orig_hex       : <suppressed --no-hex, sha256="
              f"{hashlib.sha256(orig).hexdigest()}>")
        print(f"cand_patched_hex: <suppressed --no-hex, sha256="
              f"{hashlib.sha256(patched_bytes).hexdigest()}>")

    if args.patched_out:
        Path(args.patched_out).write_bytes(patched_bytes)
        print(f"patched_out    : {args.patched_out}")

    if match:
        verdict = "RELOCATED_MATCH"
        print(f"VERDICT {verdict} ({size} bytes identical after patching "
              f"{len(patched_info)} relocation field(s); "
              f"raw candidate differed in "
              f"{sum(1 for a, b in zip(cand_window, orig) if a != b)} byte(s))")
    else:
        verdict = "RELOCATED_MISMATCH"
        lo = max(0, first_diff - 8)
        hi = min(size, first_diff + 9)
        print(f"VERDICT {verdict} first_diff=+0x{first_diff:x} "
              f"VA=0x{func_va + first_diff:x} "
              f"orig=0x{orig[first_diff]:02x} patched=0x{patched_bytes[first_diff]:02x}")
        print(f"  orig context (+0x{lo:x}..+0x{hi:x})    : "
              f"{orig[lo:hi].hex()}")
        print(f"  patched context (+0x{lo:x}..+0x{hi:x}) : "
              f"{patched_bytes[lo:hi].hex()}")
        print(f"  orig insn #{diff_info['orig_insn_index']}: "
              f"{diff_info['orig_insn']}")
        print(f"  cand insn #{diff_info['cand_insn_index']}: "
              f"{diff_info['cand_insn']}")
        print(f"  ndiff_bytes={sum(1 for a, b in zip(patched_bytes, orig) if a != b)}")

    if args.json:
        result = {
            "exe": str(exe_path), "exe_sha256": pe.sha256,
            "imagebase": pe.imagebase,
            "addr": func_va, "size": size,
            "obj": str(obj_path),
            "window_start_in_concat": win_start, "window_source": win_source,
            "sections": [{"name": s["name"], "concat_base": s["concat_base"],
                          "raw_size": len(s["raw"])} for s in text_secs],
            "alignment": alignment_mode,
            "shape_diff_insns": shape_diff_insns,
            "alignment_issues": alignment_issues,
            "orig_insns": len(orig_insns), "cand_insns": len(cand_insns),
            "orig_consumed": orig_consumed, "cand_consumed": cand_consumed,
            "relocations": patched_info,
            "orig_hex": orig.hex(),
            "cand_raw_hex": cand_window.hex(),
            "cand_patched_hex": patched_bytes.hex(),
            "verdict": verdict,
            "first_diff": diff_info if not match else None,
        }
        Path(args.json).write_text(json.dumps(result, indent=2), encoding="utf-8")
        print(f"json           : {args.json}")

    return 0 if match else 1


def main(argv):
    ap = argparse.ArgumentParser(
        description="RELOCATED BYTE MATCH checker: patch a candidate .obj's "
                    "REL32 relocations to the original target VAs, then "
                    "compare all bytes with the original image.")
    ap.add_argument("exe", help="original exe copy (PE image, AMD64)")
    ap.add_argument("addr", help="function VA, e.g. 0x14004a4b0")
    ap.add_argument("size", help="function size in bytes (decimal or 0x..)")
    ap.add_argument("obj", help="candidate unlinked .obj (COFF, AMD64)")
    ap.add_argument("--symbol", help="candidate function symbol name "
                    "(or unique substring) selecting the .text* window")
    ap.add_argument("--func-offset", type=lambda s: int(s, 0), default=None,
                    help="candidate function offset in concatenated .text*")
    ap.add_argument("--force-direct-patch", action="store_true",
                    help="patch even if a relocation's type bias does not "
                         "match insn_end-field (bypasses linker semantics)")
    ap.add_argument("--no-hex", action="store_true", help="suppress hex dumps")
    ap.add_argument("--patched-out", help="write patched candidate bytes here")
    ap.add_argument("--json", help="write structured result JSON here")
    args = ap.parse_args(argv)
    try:
        return run(args)
    except Uncheckable as e:
        print(f"UNCHECKABLE: {e}")
        return 2
    except (OSError, struct.error) as e:
        print(f"UNCHECKABLE: {e}")
        return 2
    except Exception as e:  # safety net: a checker must not traceback
        print(f"UNCHECKABLE: internal error: {type(e).__name__}: {e}")
        return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
