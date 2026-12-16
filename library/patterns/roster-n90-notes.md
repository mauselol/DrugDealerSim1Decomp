# Roster-N90 notes (12 functions, all 21 bytes)

Slice: 0x1413b7e10..0x141427b30. Result: 4 byte MATCH at cl141 /O2, 8 SEMANTIC
(relocation-only KismetExecutionMessage wrappers) verified by in-image
patched-candidate differential 8/8 each.

## Byte-MATCH forms observed
- Pair copy into out 0x1413b7e10: `mov eax,[rcx+0x80]; mov [rdx],eax; mov eax,[rcx+0x84]; mov [rdx+4],eax; mov rax,rdx; ret`.
- Fallthrough-load null guards match for both a pointer getter returning
  `Inner->Field358 or nullptr` (0x1413eb380, duplicate ret) and a bool
  equality `Self == Inner->Field30 or false` (0x14141e7c0, `sete al` into the
  inner pointer register).
- Clamp-to-min-1 0x141421d30: ternary `Second > 0 ? Second : 1` emits
  `mov eax,1; ...; test r8d,r8d; cmovg eax,r8d`; the equivalent if-form emits
  `cmovle r8d,eax` plus a reordered `mov rax,rcx` (22B, first_diff 0xa).

## KismetExecutionMessage wrappers (SEMANTIC, relocation-only)
- Eight `UKismetMathLibrary::ReportError_*` (UE4.21
  Engine/Source/Runtime/Engine/Private/KismetMathLibrary.cpp): DaysInMonth
  0x141427a50 and seven Divide_* at 0x141427a70..0x141427b30. Shape:
  `mov r8,[rip+g]; lea rcx,[rip+str]; mov dl,3; jmp FFrame::KismetExecutionMessage`
  (callee 0x14073ec20). first_diff 0x3, instructions identical-in-order=4.
- The `mov dl,3` (not `mov edx,3`) comes from UE4.21 `ELogVerbosity::Type :
  uint8` (Logging/LogVerbosity.h:16-34, Warning=3): declare the parameter as
  that uint8 enum, not `int` (int emits 5-byte `mov edx,3`, 24B total).
- FName warning globals (DivideByZeroWarning 0x142fc55a0, InvalidDateWarning
  0x142fc55b8) sit in the .data BSS tail (zero in the file image; constructed
  at runtime). Differential: patch cand rel32 fields at +3/+0xa/+0x11 to
  global/string/callee, fresh Uc per run, stop at callee entry, seed the
  global qword per case so r8 is observable; rcx string equals the UE wide
  literal exactly, rdx low byte 3 with upper bits preserved. Stock oracle
  (13-emulate-func.py, 8 cases) crashes UC_ERR_FETCH_UNMAPPED rip 0x2b48420
  inside the real callee for all eight, as expected.
