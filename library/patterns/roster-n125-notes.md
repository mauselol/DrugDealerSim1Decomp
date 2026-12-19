# Roster-N125 notes (12 small functions, all 25 B)

Slice: 0x14073e860, 0x1407454e0, 0x14091dec0, 0x1409a0ee0, 0x1409a0f00,
0x1409a6750, 0x140bb83a0, 0x140beafc0, 0x140c2abd0, 0x140cf80c0, 0x140d41fd0,
0x140d72540. 5 exact byte matches, 7 semantic (6 relocated byte matches +
1 hook differential). Decompile log was empty
(no Ghidra); sizes came from .pdata plus int3-padding extents.

## Codegen recipes that matched

- Cached-normalisation setter (0x1409a0ee0 / 0x1409a0f00, exact match):
  the obvious `int v = m ? 0x10 : 0; if (s->f != v) s->f = v;` is strength-reduced
  to `neg/sbb/and` (22 B). The MATCHING form is normalize-then-cache:
  `int v = m; if (m) v = 0x10; if (v != s->f) s->f = v;`
  -> `test edx,edx; mov eax,0x10; cmove eax,edx; cmp eax,[rcx+off]; je; mov [rcx+off],eax; ret`.
- Compare operand order matters for the `cmp` encoding: `if (v != s->f)` emits
  `3b 81 ..` (cmp eax,[mem]); `if (s->f != v)` emits `39 81 ..` (cmp [mem],eax).
  Both semantic, only one byte-matches.
- Shared false block (0x140cf80c0): `if (G && t >= 3) return true; return false;`
  gives `jne` + `setge`; the original's single `xor al,al; ret` tail block comes
  from `return G != 0 && t >= 3;` (25 B, RELOCATED_MATCH).
- float dirty-setter (0x14091dec0): a single `ucomiss; je` (no `jp`) means the
  source was compiled NaN-unaware. `/fp:precise` adds `jp` (27 B); `/fp:fast`
  byte-matches `if (v != s->Value) { s->Dirty |= 1; s->Value = v; }`.

## Tail-call collapse is a toolchain trait, not a source trait (0x1407454e0)

cl141 AND cl144 tail-collapse a final `void` indirect call to a bare `jmp`
(17 B / 20 B) even at /O1; the original keeps `sub rsp,0x28; call [rax+0x30];
add rsp,0x28; ret` (25 B). Five spellings (incl. `return voidcall;`) all
collapsed. Sibling 0x140745400 keeps its frame only because code follows its
call. Treat such rows as semantic, not fixable.

In-image hook differential recipe (reusable): map the PE at its VAs, build a
fake object graph in scratch memory (wrap->holder->sub->vtable slot->HOOK),
write a hook that stores rcx/rdx/r8/r9 to a capture page and `ret`, run the
original and the candidate bytes (unique scratch VA, no relocations needed when
the call is register-indirect) with `emu_start(entry, SENTINEL)`, and compare
the captured registers plus final rax. 8/8 seeded cases equal = SEMANTIC.
