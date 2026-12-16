# Roster-N64 notes (12 functions, all 18 bytes)

Slice: 0x141a2b9b0, 0x141a68890, 0x141aac3f0, 0x141acdac0, 0x141af8950,
0x141b234b0, 0x141b25110, 0x141b2b3b0, 0x141b2b6b0, 0x141b38b00,
0x141b70070, 0x141bbb330. 5 byte MATCH, 5 SEMANTIC (relocation-only
in-image differential), 2 failed (codegen block-order, not relocation-only).

## Reusable findings

- **u16 slot tail-jmp prevention (0x141b70070, slot +0x68, MATCH):** a
  `uint16_t`-returning wrapper tail-jmps (`mov rax,[rcx]; jmp [rax+0x68]`, 7B)
  even with a cast. Modelling the wrapper return as `uint32_t` (zero-extending
  the uint16 slot result) forces the original call frame:
  `sub rsp,0x28; mov rax,[rcx]; call [rax+0x68]; movzx eax,ax; add rsp,0x28; ret`.
- **Null-guard vtable tail-jump (0x141b2b3b0/+0x10, 0x141b2b6b0/+8, MATCH):**
  early-return form makes cl141 emit `lea eax,[rcx+1]` on the null path (it
  knows rcx==0 there). The fallthrough-load form
  `Result=1; if (Self) Result = Self->SlotN(); return Result;` byte-matches:
  `test rcx,rcx; je +7; mov rax,[rcx]; jmp [rax+slot]; mov eax,1; ret`.
- **je-layout is canonical at cl141 /O2 (0x141aac3f0, 0x141af8950, both failed):**
  orig layout is `test; jne body; <return-const block>; ret; body...` for both
  a tag-guarded getter and a null-or-(-1) getter. Five natural forms
  (early-return either polarity, fallthrough-load, ternary, nested ternary)
  plus /Ox//O1//Os//Od probes all emit the mirrored je-layout at cl141.
  Recorded failed/mismatch first_diff 0x3 (not relocation-only).
- **Ghidra string names are sanitized (0x141acdac0):** `s__NONE__...` is really
  the image bytes `(NONE)` at 0x142d71ee4. Check the literal bytes in the exe
  before copying a Ghidra string literal into a candidate.
- **Ctor objs have TWO `.text$mn` sections:** first (18B, 1 reloc) is the ctor
  body; extraction/reloc parsing must stop at the first `.text$mn` or the
  dtor-group relocs (offsets 16/34...) corrupt the patch. Applies to
  0x141b25110 (`Imf::Compressor(const Header&)`, UE4.21 ImfCompressor.cpp:56,
  `_header` ref at +8) and 0x141b38b00 (`IlmThread::Task(void*)`, arg at +8).
- **uint64 index for pair-store (0x141bbb330, MATCH):**
  `Base[static_cast<uint64_t>(Index) + 0x36] = *Source;` reproduces
  `mov eax,edx; add rax,0x36; add rax,rax; movups [rcx+rax*8],xmm0`;
  the 32-bit index form emits `add edx,0x36` instead.

## Verification

Semantic 5 via generic COFF-reloc in-image differential (workspace
`semantic_check.py`): candidate `.text$mn` at a unique scratch VA, disp32
patched from the obj relocation table to the original target VA (table
0x142d4e0a8, string 0x142d71ee4, callee 0x141b234d0 stop-at-entry, vftables
0x14286c448 / 0x1428addb8), 8 cases each, rax/writes/full-buffer equal.
Stock oracle 8/8 completes for all except 0x141b234b0 (crashes in callee).
