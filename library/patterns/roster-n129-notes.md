# Roster-N129 notes (12 functions, all 25 bytes)

Slice: 0x1412fc3d0..0x14141ea00. Result: 7 byte MATCH at cl141, 5 SEMANTIC
(relocation-only) verified by in-image patched-candidate differentials 8/8.

## Reusable findings
- **{double,int} pair copy-outs** (0x1412fc3d0 @+0x628, 0x141300f20 @+0x648,
  0x141300f50 @+0x5f0, 0x141300f90 @+0x5fc, 0x141384dd0 @+0x274): orig loads
  the int into eax FIRST, then the movsd pair, then stores eax. Plain
  `Out->Tag = Self->Tag` commits the tag store before the movsd store
  (first_diff 0x6). Local-variable form matches exactly:
  `int Tag = Self->TagX; _mm_store_sd(&Out->Value, _mm_load_sd(&Self->ValueX)); Out->Tag = Tag;`
  (pack(1) view handles the unaligned +0x5fc/+0x274 doubles).
- **Float+qword equality under /fp:fast** (0x141314b40): `Left->X == Right->X &&
  Left->Rest == Right->Rest` at /O2 /fp:fast MATCHES (compiler loads [rdx]
  first and cmps [rcx+8]). /fp:precise adds a `jp` NaN branch (27B); mixed
  operand polarities swap one of the two compare operands. NaN semantics
  differ between the fast/precise forms.
- **Temp-size from frame size** (0x1413e17a0/0x1413e1940): Ghidra shows a
  24-byte stack local at [rsp+0x20] in a 0x38 frame, but a 24-byte C++ local
  emits a 0x48 frame at cl141 /O2. A 16-byte local reproduces the 0x38 frame
  and lea exactly (only the call rel32 differs, first_diff 0x10) - frame
  size is evidence for the real temp size.
- Null-guarded vtable slot +0xf8 (0x1413be020) byte-MATCHES with a 32-slot
  bool skeleton + member early-return guard form.
- Relocation-only wrappers (global bit getter 0x141378a50 rip-disp only,
  two-call frame 0x141384c20 call+jmp rel32, temp16 pair, byte-store
  0x14141ea00): candidate instructions identical-in-order to orig, diffs
  confined to disp32 fields. Differential recipe used: candidate patched to
  orig targets at 0x144000000, fresh Uc per run, callees hook-skipped with
  deterministic returns, recorded args/rax/rsp/BUF writes compared 8/8.
