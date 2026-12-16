# Roster-N201 notes (12 functions, all 29 bytes)

Result: 12 SEMANTIC verified (byte_match=no), all RELOCATED_MATCH + unicorn differentials 8/8
(`semdiff.py` in that workspace; fresh Uc per run, cand at 0x160000000 with REL32 fields
re-targeted to the original absolute targets, chkstk hook pops return address).

## /Gs0 probe + lea global/callback + tail jmp (11x, 29B)
`mov eax,0x28; call __chkstk; sub rsp,rax; lea rdx/rcx,[rip+global]; add rsp,0x28; jmp rel32`
at cl141 /O2 /GS- /Gs0 (first_diff 0x6, 3 relocs). Two-arg form forwards rcx unchanged and
loads the global address in rdx -> 0x141a49180 (0x141a4e170/8b0/8d0/9e0, 0x141a64a10,
0x141a67a40/90); one-arg form loads it in rcx -> 0x141a48b40 (0x141a4e1a0, 0x141a64a40,
0x141a67a70); callback form loads fn 0x141a65090 in rcx -> 0x141a329e0 (0x141a650c0).
The 29B size is the 26B N150 probe-tail shape with a 7B lea replacing the 3B load.

## Guarded virtual slot +0x18 (1x, 29B)
0x141a55c90: `test rcx,rcx; je ret; <probe 0x28>; mov rax,[rcx]; call [rax+0x18];
add rsp,0x28; ret` - modelled with a holder struct (Slot00/08/10/CallSlot18), lint
LINT OK with Q5 FLAG on the private type. 1 reloc (chkstk, first_diff 0xb).
Differential: case0 null -> sentinel ret; cases1-7 seeded vtable -> stop at slot stub.
