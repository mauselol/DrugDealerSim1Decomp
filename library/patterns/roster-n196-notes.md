# Roster-N196 notes (12 functions, all 29 bytes)

Slice: 0x141a39a40..0x141a44390. Result: 12/12 RELOCATED_MATCH at cl141
`/O1 /GS- /Gs0` + in-image stop-at-callee differential 8/8 each (byte_match=no,
every function is a relocation-only wrapper). Region is OpenSSL 1.1.1 EVP code
(`.\crypto\evp\p_lib.c` strings; callee at 0x141a43120 matches `pkey_set_type`).

## /Gs0 probe + tail jmp at /O1 (12x, 29B)
Shape `mov eax,0x28; call __chkstk; sub rsp,rax; <op>; add rsp,0x28; jmp rel32`
reproduced exactly. Ops: `lea rdx/r8/r9,[global]` (context descriptor
arguments), `mov rcx,[rcx+8]; mov rcx,[rcx]` (deref chain),
`mov rcx,[rcx]; mov rcx,[rcx+0x30/0x48]` (nested member), `or r9d,-1;
xor r8d,r8d` (len=-1, str=NULL form).

## /O1 vs /O2 evidence
0x141a43080 `pkey_set_type(pkey,type,NULL,-1)` emits `or r9d,-1` ONLY at /O1;
/O2 emits `lea r9d,[rax-0x29]` (materialises -1 from the known probe size).
The other 11 match at both levels, so a slice that is "11/12 at /O2" can hide
an /O1 unit - always retry /O1 before recording a mismatch.

## Verification recipe
`21-relocated-match.py <exe> <addr> 29 <obj> --patched-out --json` gives
RELOCATED_MATCH (patches each REL32 field to the original disassembly target and
compares all bytes). semdiff.py (this workspace) then re-targets the REL32
fields for a scratch placement VA (0x150000000; the image mapping is inflated
by file-alignment raw sizes so 0x144000000 collides), hook-skips __chkstk by
popping the return address, stops at the tail target and compares all 16 GPRs +
buffer writes on 8 seeded cases. Stock oracle: UC_ERR_READ_UNMAPPED at
rip 0x141e39b1c inside __chkstk, as in N105/N132/N149/N150.
