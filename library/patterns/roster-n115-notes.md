# Roster-N115 notes (12 functions, all 23 bytes)

Slice: 0x140e6e7a0..0x14104a370. Result: 4 byte MATCH at cl141 /O2,
8 SEMANTIC relocation-only in-image patched-cand differentials 8/8
(fresh Uc per run, cand at 0x144000000, rel32/disp32 patched to orig
targets; stock `13-emulate-func.py` 8 cases run for every SEMANTIC row).

## Reusable findings
- **Threshold `> 0` vs `>= 1`** (0x140e874b0): `GlobalThreshold > 0`
  emits orig `test eax,eax; jle` (2B), `>= 1` emits `cmp eax,1; jl`
  (3B, 24B total). Global int read is `movsxd rax,[rip+...]`, then
  unsigned `cmp [rcx+8],rax; jb`. Seeded differential compares full
  rax (upper bits = sign-extended threshold, case7 rax=0x7fffff01).
- **Flag-select polarity** (0x140f3fd40): `if (Flag != 0) *Out=Field2c;
  else *Out=Field18;` byte-MATCHES (je to second block at end);
  the `== 0` spelling inverts to jne with swapped blocks.
- **Fallthrough-load count getter** (0x141019b00): `Result=0;
  if (Count108 > 0) Result = *Items100; return Result;` MATCHES
  (`cmp [rcx+0x108],0; jle xor-block`). `<= 0` early-return emits
  `jg` to the load block instead.
- **1-arg retained wrappers keep the frame too** (0x140e6e7a0,
  0x140feef20, 0x141007040; plus 2-arg 0x140ea3850 returning Second):
  `Helper(Self); return Self;` emits push rbx/sub 0x20/mov rbx,rcx/
  call/mov rax,rbx at cl141 /O2 - only call rel32 differs. Fetch-store
  sibling 0x140eebfb0 (`Self->Value = Fetch();`) same frame.
- **20-byte global copy store reorder** (0x140ec4ea0): orig loads
  Tail32 into eax, stores 16-byte movups Data, then stores eax.
  Every cl141 form probed (whole struct assign, inner-struct assign,
  explicit qwords, memcpy, _mm_loadu/storeu, local-var forms) either
  stores Tail32 right after its load (inner-struct + local Tail form
  used: 23B, same instruction multiset), emits movaps/movdqa, or a
  movsd 8-byte tail (27B). Verified SEMANTIC 8/8 seeded-global
  (disjoint fields, final writes identical).
- **Guarded tail-jmp setter** (0x14104a370): `Self->Flag82c = Value;
  if (Self->Inner850) Notify(Self->Inner850);` MATCHes except jne
  rel32 - the Inner pointer itself (rcx) is the tail arg, no
  [Inner+0x2f0] load in this function.
