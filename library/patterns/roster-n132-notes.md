# Roster-N132 notes (25-byte slice)

Slice: 0x141a49160, 0x141a4b7f0, 0x141a5a000, 0x141a758d0, 0x141a78c40,
0x141a97500, 0x141a97520, 0x141a97540, 0x141a9a2e0, 0x141aa5920,
0x141aa5940, 0x141aa5960 (all 25 bytes). 11 SEMANTIC verified
(relocation-only), 1 failed/mismatch. Differentials in `semdiff.py` of
that workspace (fresh Uc per run, cand at 0x160000000, chkstk hook pops
return address; stock oracle faults inside __chkstk at rip 0x141e39b1c
for every wrapper).

## /Gs0 probe + tail jmp (5x, direct)
25B shape `mov eax,0x28; call __chkstk; sub rsp,rax; <one op>; add rsp,0x28; jmp rel32`
reproduced exactly at cl141 `/O2 /GS- /Gs0` (first_diff 0x6, 6/6
identical-in-order; jmp disp at +0x15 also relocates). Ops: xor r8d
(0x141a49160 -> 0x141a49370, 3rd arg null), xor r9d (0x141a4b7f0 ->
0x141a4bbc0, 0x141a5a000 -> 0x141a3d3b0), `lea edx,[rax-0x27]`
(0x141a78c40 -> 0x141a78d60: cl141 emits this for `Target(a,1)` because
rax is the known probe size 0x28), `mov rdx,r8` (0x141a9a2e0 ->
0x141a47e20: forward args 1 and 3).

## /Gs0 probe + indirect slot jmp (6x)
Same probe, tail `jmp [table+slot]`, table loaded from a holder argument:
- holder at +0x70, probe 0x28: rcx/slot+0x10 (0x141a97520), r8/slot+8
  (0x141a97500), r9/slot+0x18 (0x141a97540). Model: fn-ptr table field
  `void**` at +0x70, call slot with all 4 args forwarded in place.
- holder at +8, probe 0x38 (0x141aa5920/+0x20, 0x141aa5940/+0x18,
  0x141aa5960/+0x10): the 5-argument form (5th arg on stack) is what
  makes cl141 load the table into r10 AND probe 0x38; the 4-arg form
  probes 0x28 and uses rax. Differential seeds holder+8 -> fake table
  (BUF+0x500, slots=ret stub), stop at stub, 8/8 regs/writes/stack-arg.

## Flag setter codegen-only failure (0x141a758d0)
`mov eax,1; test edx,edx; je or-block; and [rcx+0x6c],0xfffffeff; ret;
or [rcx+0x6c],0x100; ret` - behave-equal candidate (33B) recorded
failed/mismatch: cl141/cl144 CSE the field load and emit bts/btr reg
forms for every same-pointer form probed (if/else, early-return,
ternary, bitfield, /O1, /Ox, /Oi-). Only a two-distinct-pointer alias
form yielded the mem-RMW shape (but in r8). Orig compiler/TU evidently
did not CSE. In-image differential 8/8 (rax=1, writes equal).
