# Roster-N204 notes (12 functions, all 29 bytes)

Result: 12 SEMANTIC verified (byte_match=no), all RELOCATED_MATCH + unicorn differentials 8/8
(`semdiff.py` in that workspace; fresh Uc per run, cand at 0x160000000 with REL32 fields
re-targeted to the original absolute targets, chkstk hook pops return address, stop at callee).

## /Gs0 probe + lea global + tail jmp (10x, 29B) - same shape as roster-n201
`mov eax,0x28; call __chkstk; sub rsp,rax; lea rdx/rcx,[rip+global]; add rsp,0x28; jmp rel32`
at cl141 /O2 /GS- /Gs0 (first_diff 0x6, 3 relocs). Two-arg form forwards rcx unchanged and
loads the global address in rdx -> 0x141a49180 (0x141a6fbc0/0x14282c5a0, 0x141a6fbe0/0x14282c6b0,
0x141a70820/0x14282c870, 0x141a8efb0/0x142831fa0, 0x141a8eff0/0x142832010, 0x141a8f010/0x1428320c0);
one-arg form loads it in rcx -> 0x141aa71f0 (0x141a71010, global 0x142ff41d8).

## /Gs0 probe + lea r9 global + tail jmp (3x, 29B) - new register variant
`lea r9,[rip+global]` (bytes 4c 8d 0d ...) loads the global address into the FOURTH argument
register; rcx/rdx/r8 are forwarded unchanged from the wrapper's caller -> 0x141a495c0
(0x141a8efd0/0x142831fa0, 0x141a8f030/0x142832010, 0x141a8f050/0x1428320c0 - each global pairs
with the lea-rdx form above). Ghidra shows these as no-arg FUN_141a495c0() calls: read the raw
bytes, the lea r9 is invisible in the decompile. Model as a 4-arg callee and a 3-arg wrapper
forwarding Arg1/Arg2/Arg3 with &Global as the 4th argument; cl141 emits lea r9 exactly.

## /Gs0 probe + field20 load + xor r9d + tail jmp (2x, 29B)
`mov eax,0x28; call __chkstk; sub rsp,rax; mov rdx,[rdx+0x20]; xor r9d,r9d; add rsp,0x28; jmp rel32`
-> 0x141a909e0 (0x141a90750), 0x141a92c70 (0x141a92830). Modelled with a named-field holder
(Field00/08/10/18/20, Q5 FLAG debt) and `Target(Self, Other->Field20, Arg3, nullptr)`;
2 relocs only (chkstk+jmp, first_diff 0x6, identical-in-order=7). Differential needs
rdx=BUF seeded (the [rdx+0x20] load reads the formula buffer), unlike the lea forms.

## semdiff pitfall: function straddling a 4K page
0x141a8eff0 (29B) crosses the 0x141a8f000 page boundary; mapping only 0x1000 at page base
faults UC_ERR_WRITE_UNMAPPED on mem_write. Map 0x2000 instead.
