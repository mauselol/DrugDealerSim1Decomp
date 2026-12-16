# Roster-N118 notes (12 functions, all 23 bytes)

Slice: 0x141222c10..0x1412bac00. Result: 2 byte MATCH at cl141 /O2,
10 SEMANTIC relocation-only (in-image patched-cand differentials 8/8).

## Reusable findings
- **Guarded float setters need /fp:fast** (0x141222c10 +0x258, 0x141222c70
  +0x238, 0x1412ba5c0 +0x388, 0x1412ba5e0 +0x38c, 0x1412bac00 +0x274):
  `if (Value == Self->Field) return; Field = Value; Notify(Self);` at
  /fp:precise emits `ucomiss; jp +2; je ret` (25B) because NaN must not
  take the equal path. The originals are 23B `ucomiss; je ret` - NaN is
  treated as equal (no store, no notify). cl141 /O2 /fp:fast reproduces
  the exact prefix (first_diff 0x12, jmp rel32 to notify 0x1412823a0 only).
  Differential must include a NaN-vs-NaN case to prove it (no-call both).
- **Byte guarded setter operand order** (0x1412bab90 +0x24c): `Value == Field`
  emits `cmp edx,eax`; orig is `cmp eax,edx` - the `Field == Value` spelling
  (byte zero-extended vs full unsigned Value, store low byte) matches except
  the notify jmp rel32 (first_diff 0x12).
- **Virtual slots +0x510/+0x518 byte-match via fn-pointer table**
  (0x1412815c0 slot 0xa2, 0x141275d60 slot 0xa3): `Table[0xa2](Self) == 0`
  with `uint8_t (__fastcall*)(void*)` emits the exact
  `mov rax,[rcx]; call [rax+disp]; test al,al; sete al` frame - no need to
  declare 163 virtuals. Seeded-vtable differential incl. eax=0x100 (al=0)
  proves the test is al-wide.
- **GetCurrentThreadId global store** (0x141241450): `extern "C"
  __declspec(dllimport) unsigned long GetCurrentThreadId();` emits the
  `ff15` IAT form; PE imports resolve slot 0x141ea2680, global 0x142de7dd8.
  Patch both COFF relocs (disp at 0x6 and 0xc) + IAT slot to a case stub:
  8/8 final global + rax. Stock oracle faults fetching the kernel32 target.
- COFF reloc parse pitfall: NumberOfRelocations is at section header +32
  (uint16), PointerToRelocations at +24; +28 is PointerToLineNumbers.
