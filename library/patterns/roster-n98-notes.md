# Roster-N98 notes (12 functions, all 22 bytes)

Result: 6 byte MATCH at cl141 /O2, 6 SEMANTIC relocation-only (call/jmp rel32 or IAT ff15) verified by patched-candidate in-image Unicorn differential 8/8 each.

## Byte-MATCH forms
- Guarded vtable tail jmps: inner at +0x10 slot +0x40 int(1) (0x14077c1a0), holder at +0x480 bool slots +0x70/+0x78 else xor al,al (0x14080a9c0/0x14080a9e0), inner at +0x20 slot +0xe0 bool(true) (0x14085fde0). `if (P != nullptr) P->Slot(...);` / `return ... else false` emit the exact je layouts.
- Guarded flag setters: int +0xa8 / byte +0x94 vs value, on change `or byte [rcx+0x88],1` then store (0x14091dd60/0x14091f680).

## SEMANTIC relocation-only
- Call-frame pair forwarders returning true: `sub rsp,28; mov rcx,rdx; mov rdx,r8; call rel32; mov al,1` (0x1406f65f0 -> 0x1405eb620, 0x1406f67c0 -> 0x1403a2d40, first_diff 0xb). Stop-at-callee 8/8.
- Store-then-tail-jmp notify setters +0x218 code2 / +0x220,+0x224 code1 -> 0x140809af0 (0x14095efc0/0x140960f90/0x1409632c0, first_diff 0x11). Second arg must be declared unsigned char (mov dl,imm; upper edx preserved) and first arg must be Self. Differential: equal cases sentinel/no-writes, unequal stop at callee with the field store.
- ntohs getter 0x140983f50: declaring the function returning uint32_t (not uint16_t) forces the frame + ff15 IAT call + movzx eax,ax non-tail form (22B, first_diff 0xa, IAT slot 0x141ea3108); uint16 return tail-collapses to 11B ff25. Full-run differential patched the slot to a byteswap stub in both runs, 8/8 rax.
