# Roster-N28 notes (14-byte slices, 2026-12-15)

- Conditional handler wrappers `mov rcx,[rcx+off]; test rcx,rcx; jne Handler; ret`
  (0x140451d10 +0x10, 0x1407ea150 +0x28, Handler 0x1404ec100): C++
  `if (Self->Field) Handler(Self->Field);` at cl141 /O2 emits exactly this
  shape (jne rel32 directly to the external handler, disp32=0 in .obj,
  first_diff 0x9). Verified by stop-at-handler differential 8/8 (null case
  returns with rax preserved); stock oracle crashes at 0x1404ec6c5 in the
  handler singleton lazy-init.
- /Od call wrapper 0x14041d820 `sub rsp,0x28; call Callee; add rsp,0x28; ret`:
  `return Callee();` with no arguments at cl141 /Od emits it exactly
  (call rel32 only, first_diff 0x5); at /O2 it tail-jmps (5 bytes). Callee
  0x14041e420 builds the UAudioCaptureComponent class (image strings
  `/Script/AudioCapture`, `UAudioCaptureComponent`); stock oracle crashes
  at 0x1404f6a8b in the callee chain.
- Register-allocation mismatch 0x1403676c0 (`Inner->First - Inner->Second`):
  original `mov rdx,[rcx+0x28]; mov eax,[rdx+0x78]; sub eax,[rdx+0xa4]; ret`
  (14B) vs cl141 AND cl144 all tested formulations (local ptr/result/first,
  compound assign, member form, inline helper, smart-pointer operator->,
  unused 2nd arg) `mov rax,[rcx+0x28]; mov ecx,[rax+0x78]; sub ecx,[rax+0xa4]; mov eax,ecx; ret`
  (16B). Semantics identical: oracle --seed-args rax=158, harness 16/16,
  in-image differential 8/8 on varied values. Recorded SEMANTIC, byte_match=no.
- Copy forms that match: 16-byte struct assignment emits movups
  (0x14031e5f0); 16-byte pair assignment + separate int field matches
  (0x140592b00) whereas whole 20-byte struct assignment copies padding via
  movsd; two-int struct needs per-field copies (0x1407a7cf0) whereas
  whole-struct assignment emits one qword mov.
- Flag byte setters 0x1405b17a0/0x1405b1c20 match only with a uint8_t
  parameter (`(Value & 1) << n` keeps `and dl,1`); a bool parameter drops it.
