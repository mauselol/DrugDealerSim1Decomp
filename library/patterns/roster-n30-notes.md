# Roster-N30 notes (14-byte slices, 2026-12-15)

- 16-byte `movups` copy setter:
  `Owner* f(Owner* self, const FVector4f* v) { self->Field = *v; return self; }`
  byte-MATCHES at cl141 /O2: `movups xmm0,[rdx]; mov rax,rcx; movups [rcx+off],xmm0; ret`.
  Evidence: 0x14081cb70 (+0x90), 0x14081cda0 (+0x6c0), 0x14081cfc0 (+0x2d8) MATCH.
- Vtable dispatch thunk modelled with a named vtable array struct byte-MATCHES:
  `mov rcx,[rcx+0x20]; mov rax,[rcx]; jmp qword ptr [rax+0xd8]` (0x1408671d0);
  struct `{ void (__fastcall* Slots[0x1b])(FInner*); void (__fastcall* MethodD8)(FInner*); }`.
- Float array getter MATCHES with `float* Data` at +0x8 and `int Index` at +0x1c:
  `movsxd rdx,[rcx+1c]; mov rax,[rcx+8]; movss xmm0,[rax+rdx*4]; ret` (0x140c84720).
- Conditional-store codegen: `field = v ? 0x20 : 0` compiles to a neg/sbb form or a
  reversed `cmovne`; the original `test edx,edx; mov eax,0x20; cmove eax,edx` is
  reproduced only by writing `field = v == 0 ? v : 0x20` (0x140d32080 MATCH).
- Tail adapters that pass a subobject address keep `add rcx,imm32` (not `lea`) at
  cl141 /O2: `f(x){ g(&x->field, 0); }` -> `add rcx,0x1d8; xor edx,edx; jmp rel32`.
  Evidence: 0x14085a590 (relocation-only; in-image differential 8/8 at 0x14085a5a0).
- Plain `f(p){ Sub(p); }` tail-jumps (`e9 rel32`) at /O2. The original call+ret frame
  (`sub rsp,0x28; call; add rsp,0x28; ret`, 98 occurrences in .text) was not
  reproducible from source probes: `__try/__finally` adds `eb00`; a switch on a
  call result keeps the frame but needs a value-consuming expression. 0x140a17ff0
  was verified by stop-at-callee differential instead (all regs equal except rsp).
- In-image differential verifier with COFF relocation patching:
  `C:\dds-root\dds-decomp\subagents\roster-N30\semantic_diff.py` (maps the real PE, patches
  candidate REL32 fields to the original targets, stops at callee entry or return,
  compares all GPRs + buffer writes per case).
