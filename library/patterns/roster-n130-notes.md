# Roster-N130 notes - 25-byte slice (12 functions)

All 12 functions were 25 bytes. 7 byte MATCH at cl141 /O2, 3 relocation-only verified
formally, 2 honest failures.

## Byte matches
- Pair-reset initializer 0x14142fc60 (`xor eax,eax; mov [rcx],-1; mov [rcx+4],eax; mov
  [rcx+0xc],eax; mov rax,rcx; mov [rcx+8],-1; ret`): plain field assignments in memory order
  match exactly - MSVC itself sinks the last immediate store after `mov rax,rcx`.
- Null-guarded float getter 0x141438cb0: the **positive-condition** early-return form
  `if (p) return p->f; return 0.0f;` keeps the original `je <zero-block-at-end>` layout;
  `if (!p) return 0.0f;` flips to `jne` with the zero block first (first_diff 0xa).
- Compare-and-copy bool 0x14145ca50: `if (key == Self->Key) { *out = Self->Value; return true; }
  return false;` reproduces `cmp [rdx],rax; jne false; ...; xor al,al; ret` exactly.
- Guarded virtual tail jmps: a vtable skeleton of unique dummy virtuals reaches any slot.
  Slot +0x260 = index 76 (0x1414c4990, bool return), +0x140 = index 40 (0x1415a7820),
  +0x78 = index 15 (0x141593be0 with `(int Size, unsigned char Mode)` args, `movzx r8d,dl`).
- 12-byte `{double; int}` copy-out 0x141551bf0: `_mm_load_sd` / int load / `_mm_store_sd` /
  int store matches (`mov eax,[rcx+0x380]; movsd; movsd [rdx]; mov [rdx+8],eax`). A struct
  assignment pads the pair to 16 bytes and emits one `movups` (14B) instead.

## Relocation-only (SEMANTIC via 21-relocated-match.py)
- 0x1414ce560 (swap-args call wrapper), 0x14159eac0 (32-byte global default copy),
  0x1415a6910 (virtual slot +0x140 result tail-forwarded to a helper): after patching the
  COFF REL32 fields to the original target VAs the checker reports RELOCATED_MATCH with
  equal sha256 - a complete byte-level proof of the linked code. The stock 13-emulate
  oracle also completes for 0x14159eac0 (rax=BUF, 32 zero writes: the global is zero at
  rest, so the content oracle is weak; address identity comes from the relocated match).

## Honest failures - fn-pointer invocation wrappers
- 0x141587ea0 `{void*; void* Object@8; Fn@0x10; int Flag@0x18}` and 0x141587ec0
  `{...; Fn@0x10; void* Value@0x18}`, both `return true` after the call.
- Original: `mov rax,[rcx+0x10]; mov r9d,[rcx+0x18]; mov rcx,[rcx+8]; call rax`.
- cl141 /O2 always keeps `this` in rax and folds the call to `call [rax+0x10]` (first_diff
  0x4 / 0x6, 5 of 8 insns identical). 11 source forms probed across the pair (plain,
  locals, const ref, explicit deref, void* cast, union type-pun, memcpy load) - all fold.
