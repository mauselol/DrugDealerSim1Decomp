# Roster-N81 notes (12 functions, all 20 bytes)

Slice: 0x1415c38f0..0x141753fc0. Result: 5 byte MATCH at cl141 /O2, 7 SEMANTIC
(relocation-only: call/jmp rel32 or rip-relative global) verified by in-image
differential 8/8 each.

## Byte-MATCH forms observed
- **Byte bitfield setter** 0x14162d690: `unsigned char Bit6 : 1;` assignment from an
  `unsigned char` arg emits `and byte [mem],0xbf; and dl,1; shl dl,6; or [mem],dl`
  (no movzx - byte-sized bitfield keeps the arg in dl).
- **Dword bitfield setter** 0x14171eb50: `unsigned int Bit0 : 1;` assignment emits
  `and dword [mem],~1; movzx eax,dl; and eax,1; or [mem],eax`.
- **Intrusive refcount copy** 0x1416e7a80: `_InterlockedIncrement(&p->RefCount)` with the
  result unused (long field at +8) emits `lock inc dword ptr [rax+8]`; body
  `p=Self->F68; *Out=p; if(p) inc; return Out;`.
- **Indexed byte getter** 0x141707270: element size 0x50, byte at +0x18, signed int index:
  `movsxd rax,edx; lea rdx,[rax+rax*4]; mov rax,[rcx+0x28]; add rdx,rdx; movzx eax,byte [rax+rdx*8+0x18]`.
- **Null-guarded virtual slot** 0x1415fba40: named vtable skeleton (10 virtuals, slot 0x48)
  + `if (p != nullptr) return p->Slot048(); return 0.0f;` emits the tail
  `mov rcx,[rcx+8]; test rcx,rcx; je +7; mov rax,[rcx]; jmp [rax+0x48]; xorps xmm0,xmm0; ret`
  (no relocation - byte exact). The `!= nullptr`-first form is what puts `je` before the jmp.

## Relocation-only wrappers (SEMANTIC)
- Three `sub rsp,0x28; add rcx,8; call rel32; mov al,1; add rsp,0x28; ret` forwarders
  (0x1415c38f0/0x1415d6c20/0x1415d6c40) - callees are allocator size/stat reporters.
- `sub rsp,0x28; mov rcx,[rcx+8]; call rel32; mov al,1; ...` 0x1416ca180 (shared-ptr assign).
- `sub rsp,0x28; call rel32; test rax,rax; setne al; ...` 0x14161aab0.
- Null-guarded tail `jmp rel32` 0x141753fc0.
Differential technique: patch the candidate's single rel32 field in the extracted
`.text` to the original target, run orig at its VA and cand at 0x144000000 in a fresh
Uc per case, stop at the callee entry (`emu_start(start, until=callee)`) and compare
all GPRs/XMMs + writes. For the rip-relative global getter 0x1415f9ad0 the patched
slot page was seeded to the shipped initial value (3) and alternating null/seeded
holder cases proved both return paths.
