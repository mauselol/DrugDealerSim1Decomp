# Roster-N92 notes (12 functions, all 21 bytes)

Slice: 0x14175d930..0x141ac75a0. Result: 8 plain byte MATCH at cl141 /O2,
1 byte MATCH only with /fp:fast, 2 SEMANTIC (in-image differential 8/8),
1 failed (instruction selection).

## Reusable findings
- **Small-struct sret getters** (0x14175d930/0x14175dea0/0x14175e560/0x14175e580):
  `struct FView { void* Data; int32 Count; };` returned by value. As a MEMBER
  function (this=RCX) the hidden return slot is RDX, so the original is
  `lea rax,[rcx+off]; mov dword [rdx+8],0; mov [rdx],rax; mov rax,rdx; ret`.
  A FREE function puts the sret pointer in RCX and shifts the object to RDX -
  wrong bytes. Always model these as members. All four byte-MATCH.
- **/fp:fast for NaN-tolerant float compares** (0x1418c53c0):
  `return a > 0.0f && b > 0.0f;` at /fp:precise -> `movss xmm0,[a]; xorps xmm1,xmm1;
  comiss xmm0,xmm1; jbe` (29B). With /fp:fast -> `xorps xmm0,xmm0; comiss xmm0,[a];
  jae; comiss xmm0,[b]; jae; mov al,1; ret; xor al,al; ret` = exact 21B MATCH.
  The `jae` (not `ja`) proves the original TU used fast float semantics.
- **/Gs0 stack-probe artifact** (0x141a503f0): a plain `Self->Callback28();`
  tail call compiles to `mov eax,0x28; call __chkstk; sub rsp,rax; add rsp,0x28;
  jmp [rcx+0x28]` when the TU probes every frame. cl141 /O2 /Gs0 reproduces the
  original 21 bytes except the __chkstk call rel32 (relocation-only).
  Sibling 0x141a50410 probes a 0x20 frame the same way.
- **MSVC always tail-calls a final member call** at /O2 (also /O1, /Os, /Ob0,
  /GS, /guard:cf): `Member.Call()` -> `add rcx,imm; jmp rel32`. Original
  0x141766e40 instead keeps `sub rsp,0x28; add rcx,0x3e0; call rel32; add rsp,0x28;
  ret` - an older/other compiler. Verified by in-image differential at callee
  entry (rcx/rdx/r8/r9 equal; rsp differs by 0x28 by design, alignment equal).
- **Instruction-selection failure** (0x141a4fca0): original
  `mov word [rax],0; ...; mov eax,2`, cl141 always materialises the zero
  (`xor edx,edx; mov [rax],dx; ...; lea eax,[rdx+2]`) for every source form
  tried (aggregate/brace init, memset/memcpy, __stosw, C mode, /O1,/Os,/Ox, 14.44).
  No relocation involved, so no semantic fallback - recorded failed.
