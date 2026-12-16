# Roster-N103 notes (12 functions, all 22 bytes)

Result: 0 byte MATCH, 12 SEMANTIC (byte_match=no), all differentials 8/8
(`obj/semdiff103.py` in that workspace; fresh Uc per run, cand at 0x160000000).

## Stack-probe entry fragments (11x)

Shape: `mov eax,0x28; call __chkstk(0x141e39b00); sub rsp,rax; add rsp,0x28; jmp body`
at 0x141a40020/0x141a42920/0x141a42940/0x141a42960/0x141a46750/0x141a4d930/
0x141a56690/0x141a650e0/0x141a6f590/0x141a6f5b0/0x141a6f5d0.
Candidate is the plain 5-byte tail jmp (`e900000000`); 3 cl141 `_alloca` forms
probed (const/var/dead) emit rbp frames, not this sequence.
Stop-at-body differential 8/8 with the chkstk hook-skipped (hook pops the
return address, rsp+=8): rcx/rdx/r8/r9/r10/r11/rsp/xmm0/writes equal at the
body. rax differs (orig 0x28 vs cand incoming) but every body writes
`mov eax,imm` (0x20/0x28/0x30/0x38/0x50) before any rax read, so it is dead.
Probe page-touch side effect disclosed, not reproduced. Stock oracle faults
inside chkstk at gs:[0x10] (rip 0x141e39b1c). Same family as roster-N102.

## Table getter (1x) — signed-guard form is relocation-only exact

0x141a4a0c0: `cmp ecx,0x1e; ja ret0; movsxd rax,ecx; lea rcx,[rip+0x142821b60];
mov eax,[rcx+rax*4]; ret; xor eax,eax; ret` — 31-entry int table preceding
OpenSSL strings. Matches at cl141 /O2 only as signed `int Index` with
`Index>=0 && Index<0x1f` (folds to cmp 0x1e/ja); unsigned-int and long-long
forms emit jae+mov eax / movsxd-load layouts. first_diff 0xb (lea disp),
identical-in-order=8/8. Patched-cand differential (lea patched to
0x142821b60, disp at cand+0xb, next-insn CANDVA+0xf) 8/8 for indices
-3,-1,0,3,16,30,31,100 -> rax 0,0,0,1024,65536,2048,0,0. Stock oracle is
weak here (ecx=0 from BUF, table[0]=0 for every case).
