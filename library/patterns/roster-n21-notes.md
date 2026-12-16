# Roster-N21 notes (13-byte slices, 2026-12-15)

- Atomic increment MATCH: `_InterlockedIncrement(&longField)` at cl141 /O2 /GS-
  emits `mov eax,1; lock xadd [rcx+off],eax; inc eax; ret` (13 bytes), avoiding
  `<atomic>` template sections that pollute .obj section extraction.
  Evidence: 0x1403d5150 (+0x1c), 0x1403d5160 (+0x20) MATCH.
- Homing string getter: `mov [rsp+8],rcx; lea rax,[rip+str]; ret`
  (0x14041e0a0, L"/Script/AudioCapture") is reproduced at cl141 /Os but not
  /O2 (lea+ret only). Stock Unicorn oracle faults because the homing store
  overwrites its sentinel slot at [rsp+8]; use a single-return-sentinel
  differential instead.
- LCG step 0x1400baac0: `State*1664525+1013904223` at cl141 /O2 emits
  `imul eax,ecx,..; add eax,..` vs original `imul ecx,ecx,..; lea eax,[rcx+..]`;
  semantics identical for all low32 inputs (verified with rcx upper garbage set).
