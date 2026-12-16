# Roster-N205 notes (12 functions, all 29 bytes)

Result: 12 SEMANTIC verified (byte_match=no), all RELOCATED_MATCH + unicorn differentials 8/8
(`semdiff.py` in that workspace; fresh Uc per run, cand at 0x160000000 with REL32 fields
re-targeted to the original absolute targets, chkstk hook pops return address, stop at target).

## /Gs0 probe + lea global/callback + tail jmp (10x, 29B)
`mov eax,0x28; call __chkstk; sub rsp,rax; lea rcx/rdx/r8/r9,[rip+global]; add rsp,0x28; jmp rel32`
at cl141 /O2 /GS- /Gs0 (first_diff 0x6, 3 relocs).
- lea rcx (one-arg global) -> 0x141aa71f0 (0x141a96570/0x142ff43a8, 0x141a96c60/0x142ff43b0,
  0x141aabc30/0x142ff4400).
- lea rdx (two-arg) -> 0x141a49180 (0x141a990f0/0x142833110, 0x141a99130/0x142832dc0,
  0x141a99150/0x142832d50, 0x141a9b720/0x142834240).
- lea r9 (fourth-arg global) -> 0x141a495c0 (0x141a99180/0x142832dc0, 0x141a991a0/0x142832d50),
  same as roster-n204.
- lea rdx callback (function address) -> 0x141a32af0 (0x141a9b740/0x141a9bc80): pass an
  `extern void Callback();` name through a `void (*)()` parameter, cl141 emits lea rdx.

## /Gs0 probe + lea r8 global + tail jmp (1x, 29B) - r8 variant with a dead incoming arg
0x141a991c0: `lea r8,[rip+0x142832dc0]; jmp 0x141a4b7f0`; rcx/rdx/r9 forwarded unchanged,
incoming r8 is DISCARDED. Declaring the wrapper with only 3 params (the third being the
forwarded r9 value) makes cl141 emit `mov r9,r8; lea r8,[...]` (32B, first_diff 0x6) because
the wrapper's third param lives in r8. Correct model: 4-param wrapper with a dead third param
`W(void* Arg1, void* Arg2, void* Discarded, void* Arg4) { Target(Arg1, Arg2, &Global, Arg4); }`
-> exact 29B `lea r8` form.

## /Gs0 probe + field20 load + xor r9d + tail jmp (1x, 29B) - same as roster-n204
0x141a950b0: `mov rdx,[rdx+0x20]; xor r9d,r9d; jmp 0x141a95360`. Modelled with a named-field
holder (Field00/08/10/18/20, Q5 FLAG debt) and `Target(Self, Other->Field20, Arg3, nullptr)`.
Differential needs rdx=BUF seeded (the [rdx+0x20] load reads the formula buffer).
