# Roster-N120 notes (all 24-byte functions)

Slice of twelve 24-byte functions: 4 byte MATCH at cl141 /O2, 8 relocation-only SEMANTIC by
in-image Unicorn differential 8/8. Workspace evidence: C:\dds-root\dds-decomp\subagents\roster-N120.

- 0x140fba910 byte MATCH: zero-init `void* a,b,c,d; bool flag;` field stores + `return self`
  emits `xor eax,eax` reused for four `mov [rcx+off],rax` then `mov [rcx+0x20],al; mov rax,rcx`.
- 0x140fdf140 byte MATCH: `bool F(void* unused, C* o) { return o->Slot20() == 5; }` - virtual
  slot 0x20 on the 2nd arg emits `mov rax,[rdx]; mov rcx,rdx; call [rax+0x20]; cmp eax,5; sete al`.
- 0x140f24e90 byte MATCH: embedded polymorphic object at +0x570, virtual slot 0x18 emits
  `add rcx,0x570; mov rax,[rcx]; call [rax+0x18]` (rcx = address of subobject, not loaded ptr).
- 0x141002970 byte MATCH: `self->Slot08(); return value;` keeps value in rbx across the call.
- 0x140c504c0 (relocation-only jne): conditional tail jump into a slow-path function reproduces
  as `if (Flag) { Slow(...); return; } ((void(*)(V*))Self->VTable[5])(Self);` - the vtable call
  must be a raw function-pointer through `Self->VTable`, NOT a virtual call on a separate
  vtable-holder type (that emits an extra `mov rcx,[rcx]`, 27B).
- 0x140c77150: taking `&param` of the 2nd arg emits the home store `mov [rsp+0x10],rdx` at entry
  then `lea rcx,[rsp+0x38]` after `sub rsp,0x28`.
- 0x140c77b10: index arrives in edx - the source has an unused first parameter; the global
  pointer load makes it relocation-only (target 0x142f835f0, not 0x142f82bf0 - mind the addend).
- 0x140d25a70 / 0x141003090: null-guarded tail calls; arg loads run right-to-left (rdx before
  ecx), constant 3rd arg lands in r8d; trailing shared `ret` is part of the 24 bytes.
- 0x140dc1320: `return !g1 && g2;` on two byte globals (short-circuit gives cmp/jne/cmp/je).
- 0x140e81ea0 / 0x140f495f0: base-init call + flag store; verified by hook-skip differential
  (simulate the callee's `ret` in the code hook, then compare the final store and GPRs).
- Large offsets in view structs: `void* Unknown[N];` prefix arrays (N = gap/8) parse as Q5 debt;
  avoid char filler arrays named pad/filler (refused).
