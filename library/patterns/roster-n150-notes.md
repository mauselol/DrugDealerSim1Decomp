# Roster-N150 notes (12 functions, all 26 bytes)

Result: 2 byte MATCH at cl141 /O2 /GS-, 10 SEMANTIC relocation-only
(/Gs0 probe wrappers), differentials 8/8 via hooked in-image differential
(`semdiff.py` in that workspace; fresh Uc per run, cand at 0x160000000,
chkstk hook pops return address, stop at tail target; stock oracle faults
inside __chkstk as in N105/N132).

## Byte MATCHES
- 0x141a50750: six nullptr field stores (`xor eax,eax` + `mov [rcx+k],rax`
  k=0,8,0x10,0x18,0x20,0x28) - plain named `void*` fields reproduce exactly.
- 0x141a58190: `if (Flag==0 || Self->Field08==0) Field10=0; else Field10=1;`
  reproduces `test edx,edx; je zero-block; cmp [rcx+8],0; je zero-block;
  mov [rcx+0x10],1; ret; zero: mov [rcx+0x10],0; ret` exactly (shared
  zero block fallthrough order matters; no ternary needed).

## /Gs0 probe + `mov rcx,[rcx+0x18]` + tail jmp (10x, 26B)
`mov eax,0x28; call __chkstk(0x141e39b00); sub rsp,rax; mov rcx,[rcx+0x18];
add rsp,0x28; jmp rel32` - the member-load variant of the N132 probe
forwarders: model as `Target(Self->Field18)` with a holder struct whose
named field sits at +0x18. cl141 /O2 /GS- /Gs0 emits exactly this
(first_diff 0x6, 6/6 instructions identical-in-order; call disp at +0x6
and jmp disp at +0x15 both relocate). Targets: 0x141a50d30->0x141a71c90,
0x141a50d50->0x141a71d00, 0x141a50da0->0x141a71fd0, 0x141a50dc0->0x141a72040,
0x141a50e00->0x141a34e20, 0x141a50e20->0x141a351c0, 0x141a50e40->0x141a35250,
0x141a50e80->0x141a72170, 0x141a50ea0->0x141a72790, 0x141a50ec0->0x141a72840.
Differential: marker qword seeded at buffer+0x18 arrives in rcx at the
target; rax=0x28, rsp restored, rdx/r8/r9/r10/r11 and buffer writes equal.
