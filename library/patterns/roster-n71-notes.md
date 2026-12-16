# Roster-N71 notes (12 functions, all 19 bytes)

Slice: 0x141942950, 0x141942970, 0x141952470, 0x1419fe650, 0x141a6bc30,
0x141ac8270, 0x141b14b80, 0x141b93340, 0x141bae140, 0x141bae160,
0x141bb8490, 0x141bc5a00. 4 byte MATCH, 7 SEMANTIC (in-image Unicorn
differential 8/8, candidate .text patched to original reloc targets),
1 failed.

- **Grid index order** (0x141bae140 setter / 0x141bae160 getter): orig
  `imul edx,[rcx+0x20]; mov eax,r8d; add rdx,rax; mov rax,[rcx]`. Plain
  `Data[(uint)(row*Stride)+col]` at cl141 /O2 schedules the Data load
  before the add and uses `add rdx,r8` (16B, mismatch). The formulation
  `unsigned long long Index = (unsigned int)(Row * Stride); Index +=
  (unsigned long long)Column; Data[Index] = ...` reproduces the exact
  19-byte sequence in both setter and getter (byte MATCH).
- **Homed-rcx call+ret thunk** (0x141bc5a00, failed): orig
  `mov [rsp+8],rcx; sub rsp,0x28; call callee; add rsp,0x28; ret`.
  Plain/member forwarders tail-jmp (5B) at cl141 /O2; /Od and
  __vectorcall add a reload `mov rcx,[rsp+0x30]`; variadic homes all
  four arg regs; __try/__finally inhibits the tail call but adds nop/EH
  state and no home. No tested formulation matches; recorded
  failed/mismatch (first_diff 0x0).
- Relocation-only callers (0x141942950/970 identical-in-order 6/6,
  first_diff at call rel32): verified with stop-at-callee-entry +
  hook-return differential (set RAX pattern at callee entry, resume at
  stack return address) 8/8; stock oracle completes for these.
