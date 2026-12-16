# Roster-N126 notes (25-byte slice)

Slice: 0x140e404e0, 0x140ee9ac0, 0x140efaeb0, 0x140fa9890, 0x14101b840,
0x141025530, 0x14104a310, 0x14104a330, 0x14104d7f0, 0x1410501b0,
0x141050670, 0x141051e70 (all 25 bytes). 7 byte MATCH, 5 SEMANTIC
(in-image patched-candidate differentials 8/8 in `semdiff.py` of that
workspace; fresh Uc per run).

## Shapes
- MATCH: inner-field copy-outs — `*Out = Inner78->Field5F0; return
  &Inner78->Field5F8;` (0x140e404e0, pointer reload after the store is
  automatic) and the unaligned pair copy at 0x140ee9ac0 (packed view:
  out[0] from +0x74c, out[1] from +0x738); null-guarded double deref
  0x14101b840 in fallthrough-load form; guarded virtual slot +0x230
  (index 70) bool tail-jmp 0x141025530 in fallthrough form (early-return
  emits the jne layout); guarded byte setters +0x629/+0x371 and
  +0x628/+0x370 (0x14104a310/330); guarded int pair setter
  +0x1a8/+0x170 (0x14104d7f0).
- Relocation-only SEMANTIC: swapped-arg call + return true 0x140efaeb0
  (identical-in-order 8/8, first_diff 0xe — cl141 keeps the 0x28 frame
  because `mov al,1` follows the call); three float entry fragments
  0x1410501b0/0x141050670/0x141051e70 `movss [rcx+off],xmm1; mov
  rcx,[rcx+inner]; test; jne cont; ret` — continuations decompiled
  separately: 0x14091e8b0 (9B, stores at inner+0x268), 0x140961fa0 (16B,
  clears inner+0x418 bit 0x10, stores inner+0x2d8), 0x1409631c0 (226B
  value-setter body). Model `if (Inner) Continue(Inner, Value);` emits
  jne+ret exactly except rel32 (first_diff 0x14). Note 0x141051e70's
  batch decompile merged the 226B continuation body into the 25B entry —
  the bytes (not the decompile) define the fragment.
- Disclosed collapse SEMANTIC: store at +0x58 then subobject-assign at
  +0x60 (0x140fa9890, callee 0x14023b840 is a text-object assign) —
  orig keeps a 0x28 call frame; cl141 at /O1//O2//Ox and cl144 all
  tail-jmp collapse it (10 probed forms incl. return-ref/variadic/
  try-catch). Differential stop-at-callee 8/8 with rsp_delta -0x30
  disclosed. Same family as roster-n121-notes collapses.
