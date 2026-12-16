# Roster N106 notes

Slice: 12x 22-byte functions (141bc3d10,141bc75f0,141c4a010,141c57f80,141c7eff0,141c9c230,141caa2a0,141cb1080,141d27470,141d575f0,141d58910,141db1db0)

- 8/12 were /Od home-store-form functions (arg spills to shadow space then reload). They byte-matched with cl141 `/Od /GS- /c` (not /O2): simple dword setters (obj+off)=val, a field copy (obj+5C)=(obj+60), a 4-arg bool-return-zero, a double getter (obj+0x20) with unused xmm1 arg, and an empty 4-arg void. Evidence: 0x141c4a010 etc. all MATCH exact 22B.
- 0x141bc3d10: vtable slot-0 tail dispatch `(*obj->VTable)(obj, pair->Ptr, pair->Value, ctx)` matched /O2 cl141 exactly (indirect jmp, no relocs).
- 0x141db1db0: null-or-(-1) guard then `add rcx,8; jmp callee` tail call. Byte diff is only jmp rel32 (relocation-only). SEMANTIC verified by in-image unicorn differential (5 cases: null/-1 return 0, 3 call-path cases stopping at callee entry) with patched rel32.
- 0x141bc75f0: `A(); B(rax)` wrapper. /O2 tail-calls B (jmp) but original does call+epilogue+ret; plus 2 call rel32s. Partial in-image diff confirms identical state reaching callee1. Callees crash under emulation so full semantic blocked.
