#!/usr/bin/env python3
"""
confirm_match.py - controller's independent MATCH confirmation.
Never trusts an agent's orig_hex: the original bytes are re-derived from the
pristine exe copy by PE RVA mapping. A claimed match is CONFIRMED only if
  row.orig_hex == pristine bytes at (addr,size)  AND  row.cand_hex == row.orig_hex
and, when the agent's .obj still exists, the .text$mn bytes re-extracted from it
equal the pristine bytes too.
Usage: confirm_match.py [--exe <exe>] [--root C:\\dds-root\\dds-decomp\\subagents]
Exit code: 0 all claimed matches confirmed (or none), 1 any refuted/uncheckable.
"""
import csv, struct, sys
from pathlib import Path

DEFAULT_EXE = Path(r"C:\dds-root\dds-decomp\work\exe-copy\DrugDealerSimulator-Win64-Shipping.exe")
ROOT = Path(r"C:\dds-root\dds-decomp\subagents")

def opt(argv, flag, default):
    return argv[argv.index(flag) + 1] if flag in argv else default

def load_sections(data):
    pe = struct.unpack_from("<I", data, 0x3c)[0]
    nsec = struct.unpack_from("<H", data, pe + 6)[0]
    optsz = struct.unpack_from("<H", data, pe + 20)[0]
    imagebase = struct.unpack_from("<Q", data, pe + 24 + 24)[0]
    soff = pe + 24 + optsz
    secs = []
    for i in range(nsec):
        o = soff + i * 40
        name = data[o:o+8].rstrip(b"\x00").decode(errors="replace")
        vsize, vaddr, rsize, raddr = struct.unpack_from("<IIII", data, o + 8)
        secs.append((name, vaddr, vsize, raddr, rsize))
    return imagebase, secs

def pristine_bytes(data, imagebase, secs, va, size):
    rva = va - imagebase
    for name, vaddr, vsize, raddr, rsize in secs:
        if vaddr <= rva < vaddr + max(vsize, rsize):
            off = raddr + (rva - vaddr)
            return data[off:off + size]
    raise ValueError(f"VA 0x{va:x} not mapped")

def text_of_obj(obj):
    d = obj.read_bytes()
    n = struct.unpack_from("<H", d, 2)[0]
    o = struct.unpack_from("<H", d, 16)[0]
    s = 20 + o
    for i in range(n):
        h = s + i * 40
        name = d[h:h+8].rstrip(b"\x00").decode(errors="replace")
        sz = struct.unpack_from("<I", d, h + 16)[0]
        raw = struct.unpack_from("<I", d, h + 20)[0]
        if name.startswith(".text"):
            return d[raw:raw + sz]
    return None

def main(argv):
    exe = Path(opt(argv, "--exe", DEFAULT_EXE))
    root = Path(opt(argv, "--root", ROOT))
    data = exe.read_bytes()
    imagebase, secs = load_sections(data)
    confirmed = refuted = uncheckable = 0
    problems = []
    # expected function extents come from the analysed inventory, never from agents
    inv = {}
    invp = Path(r"C:\dds-root\dds-decomp\inventory\all-functions.csv")
    if invp.exists():
        for ln in open(invp, encoding="utf-8-sig"):
            parts = ln.strip().removeprefix("FUNC,").split(",")
            if len(parts) >= 2 and parts[0].startswith("0x"):
                try: inv[parts[0].lower()] = int(parts[1])
                except ValueError: pass
    for res in sorted(root.glob("*/results*.csv")):
        agent_dir = res.parent
        rows = list(csv.DictReader(open(res, encoding="utf-8-sig")))
        for row in rows:
            if (row.get("status") or "").strip().lower() not in ("verified", "verified_semantic"):
                continue
            try:
                addr = int(row["addr"], 16)
                size = int(str(row.get("size") or 0), 0)
            except (KeyError, ValueError) as e:
                uncheckable += 1
                problems.append(f"{agent_dir.name} {row.get('addr','?')}: malformed row ({e})")
                continue
            if size <= 0:
                uncheckable += 1
                problems.append(f"{agent_dir.name} {row['addr']}: no size claimed")
                continue
            expected = inv.get(row["addr"].strip().lower())
            if expected is None:
                uncheckable += 1
                problems.append(f"{agent_dir.name} {row['addr']}: not a known function start in the inventory")
                continue
            if size != expected:
                refuted += 1
                problems.append(f"{agent_dir.name} {row['addr']}: REFUTED claimed size {size} != inventory extent {expected} (partial-match window)")
                continue
            claimed_orig = (row.get("orig_hex") or "").strip().lower()
            claimed_cand = (row.get("cand_hex") or "").strip().lower()
            try:
                truth = pristine_bytes(data, imagebase, secs, addr, size)
            except ValueError as e:
                uncheckable += 1
                problems.append(f"{agent_dir.name} {row['addr']}: {e}")
                continue
            truth_hex = truth.hex()
            if not claimed_orig:
                uncheckable += 1
                problems.append(f"{agent_dir.name} {row['addr']}: no orig_hex claimed")
                continue
            if claimed_orig != truth_hex:
                refuted += 1
                problems.append(f"{agent_dir.name} {row['addr']}: REFUTED orig_hex {claimed_orig} != pristine {truth_hex}")
                continue
            is_semantic = (row.get("byte_match") or "").strip().lower() != "yes"
            if is_semantic:
                # semantic row: candidate bytes are EXPECTED to differ only in
                # relocations; the evidence to audit is the recorded semantic test.
                if (row.get("notes") or "").startswith("SEMANTIC:"):
                    confirmed += 1
                    print(f"SEMANTIC (byte diff expected) {agent_dir.name} {row['addr']} {row.get('name','')}")
                else:
                    uncheckable += 1
                    problems.append(f"{agent_dir.name} {row['addr']}: semantic row without SEMANTIC evidence")
                continue
            if claimed_cand != claimed_orig:
                refuted += 1
                problems.append(f"{agent_dir.name} {row['addr']}: REFUTED cand {claimed_cand} != orig {claimed_orig}")
                continue
            obj_dirs = [agent_dir / "obj"] + sorted(agent_dir.glob("obj*"))
            objs = [o for od in obj_dirs if od.exists() for o in od.glob("*.obj")]
            obj_match = obj_seen = False
            for o in objs:
                t = text_of_obj(o)
                if not t:
                    continue
                obj_seen = True
                if t[:size].hex() == truth_hex:
                    obj_match = True
                    break
            if obj_match:
                confirmed += 1
                print(f"CONFIRMED (orig+cand+obj) {agent_dir.name} {row['addr']} {row.get('name','')}")
            elif obj_seen:
                refuted += 1
                problems.append(f"{agent_dir.name} {row['addr']}: REFUTED - objects exist but none matches the pristine bytes")
            else:
                confirmed += 1
                print(f"CONFIRMED (orig+cand; no obj kept) {agent_dir.name} {row['addr']} {row.get('name','')}")
    print(f"\nsummary: confirmed={confirmed} refuted={refuted} uncheckable={uncheckable}")
    for p in problems:
        print("  ", p)
    return 1 if (refuted or uncheckable) else 0

if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
