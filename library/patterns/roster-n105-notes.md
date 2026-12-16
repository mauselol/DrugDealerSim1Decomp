# Roster-N105 notes (12 functions, all 22 bytes)

Result: 3 byte MATCH at cl141 /O2, 9 SEMANTIC (byte_match=no), all differentials 8/8
(`semdiff.py` in that workspace; fresh Uc per run, cand at 0x160000000, both rel32 fields patched).

## /Gs0 reproduces the stack-probe entry block EXACTLY

`void Fwd() { Target(); }` compiled with cl141 `/O2 /GS- /Gs0` emits the complete 22-byte
stack-probe entry block `mov eax,0x28; call __chkstk(0x141e39b00); sub rsp,rax; add rsp,0x28; jmp Target`
- byte-identical to the original except the two rel32 fields (relocation-only, first_diff 0x6,
ddscheck "5 instructions identical-in-order"). Arities 0-4 all probe 0x28; a 5th stack arg grows
the probe to 0x38 (and adds the arg store). WITHOUT /Gs0 the same source collapses to a bare
5-byte `jmp rel32`. This supersedes the earlier "_alloca forms do not reproduce it" notes
(roster-N102/N103): the probe is a /Gs0 codegen artifact, not alloca.

Evidence: 0x141a9a6b0/0x141a9a740/0x141ac04e0/0x141ac08c0/0x141ad8280/0x141ad82a0/0x141aea930.
Differential: stop at the body target with the chkstk call hooked (hook pops the return address);
rax at body = 0x28 in BOTH runs, rcx/rdx/r8/r9/r10/r11/rsp/xmm0/writes equal.

## 32-byte pair copy: ONE aggregate assignment, not two Vec4 assignments

0x141bada70 byte-MATCHES only as `*(Vec4Pair*)(Self+0x210) = *Src;`
(`movups xmm0,[rdx]; movups [rcx+0x210],xmm0; movups xmm1,[rdx+0x10]; movups [rcx+0x220],xmm1`).
Two separate 16-byte field assignments reuse xmm0 for the second lane (first_diff 0xc).

## 5-arg call wrapper keeps a real frame

0x141b0f950 = `return Impl(ctx, buf, a3, a4, -1);` at /O2 emits
`sub rsp,0x38; mov dword [rsp+0x20],-1; call rel32; add rsp,0x38; ret` (22B, only the call
relocates). The callee 0x141b0f970 reads its 5th stack arg at [rsp+0x28] == -1. With /Gs0 the
same call gets the 0x38 probe prefix instead (31B, no match).
