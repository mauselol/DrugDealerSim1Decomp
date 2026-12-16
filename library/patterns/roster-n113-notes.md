# Roster-N113 notes (23B slice)

- 0x1406e2530 guarded vtable tail slot +0xc8 and 0x1407ac5a0 pair-float quad fill: byte MATCH at cl141 /O2.
- 8-byte local float-pair buffer (0x14096ffb0): `sub rsp,0x28; lea rdx,[rsp+0x38]` — MSVC allocates the
  8B local at entry_rsp+0x10 (rdx home area), NOT in its own frame. A 24B buffer form emits
  `sub rsp,0x48; lea rdx,[rsp+0x20]` instead. Helper writes only [rdx] and [rdx+4] and returns rdx.
  Size the buffer from the helper's stores, not from a decompiler's guessed local array size.
- 0x14081b230 many-arg tail forwarder: 12-arg signature with `unsigned char` stack args 11/12
  makes cl141 emit exactly `movzx eax,byte [rsp+0x60]; mov [rsp+0x60],al; movzx... [rsp+0x58]...`
  then the tail jmp — the byte reload/store-back is stack-byte-arg canonicalization, identity-valued.
- 10/12 relocation-only (call/jmp rel32, one call+IAT rip pair): patched-candidate in-image
  differentials 8/8 each (fresh Uc per run, cand at 0x160000000); stock oracle crashes inside
  the real callees for all 10.
