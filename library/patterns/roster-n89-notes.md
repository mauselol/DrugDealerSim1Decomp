# Roster-N89 notes (21-byte slice)

Slice: 0x141186de0, 0x141217290, 0x141218a30, 0x141219cc0, 0x14123dcf0,
0x14127f900, 0x14127fca0, 0x141280670, 0x141284740, 0x1412ce2a0,
0x1412e3610, 0x14136f6d0. 7 byte MATCH, 5 SEMANTIC (in-image differential
in `semantic_diff.py` of that workspace; fresh Uc per run).

## Reusable findings
- **Int-returning tail callee preserves branch layout** (0x141217290):
  `int F(S*,bool){ if(b) return Callee(S,0); return Callee(S,7); }` emits
  orig `test dl,dl; je; xor edx,edx; jmp; mov edx,7; jmp` (relocation-only).
  Void/ternary forms emit a 22B cmov sequence (`movzx eax,dl; cmove edx,r8d`)
  at cl141 /O2 - rejected.
- **One-float receiver lands in xmm1** (0x14136f6d0): `Global->Receive(v)`
  with `Receive(float)` emits orig `movaps xmm1,xmm0; jmp receiver` exactly
  (positional register: this=rcx is arg0, the float is arg1). A two-float
  form adds a redundant `movaps xmm2,xmm0` (24B). Callee entry
  `addss xmm1,[rcx+8]` at 0x14136f6f0 confirms single-float signature.
- **`or eax,-1` idiom again** (0x14123dcf0): byte-minus-one getter matches
  orig layout in the `if(Field) return Field-1; return -1;` form except the
  zero path: orig `83c8ff or eax,-1`, cl141 `b8ffffffff mov eax,-1` (19+
  forms probed; see compiler-notes/msvc-quirks.md). Verified SEMANTIC by
  stock oracle 8/8 + native harness + sentinel-stop differential incl.
  byte=0 -> 0xffffffff.
- **Conditional jne to a shared continuation head** (0x141284740):
  head clears bit0 at +0xa8, tests +0xab & 0x60, `jne 0x141277180` (that
  address is the next function's own entry and returns to the original
  caller). `if(flags) Continue(Self);` reproduces jne+ret byte-exactly
  except rel32. Differential stops at the continuation entry (or ret).
- Null-guarded nested getters in this slice match only in fallthrough-load
  form (`Result=nullptr; if(Inner) Result=Inner->Value; return Result;`),
  consistent with earlier slices.
