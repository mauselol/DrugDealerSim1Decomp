# Roster-N63 notes (12 functions, all 18 bytes)

Slice: 0x1415fb6b0, 0x1416cf2c0, 0x1418e32c0, 0x1418e3970, 0x1418fe630,
0x141957680, 0x1419744f0, 0x1419dd0c0, 0x141a21f30, 0x141a24e60,
0x141a2b970, 0x141a2b990. 7 byte MATCH, 5 SEMANTIC (in-image differential 8/8).

## Shapes
- **EH-state stub** (0x141a21f30): `sub rsp,0x38; mov [rsp+0x20],-2; add rsp,0x38; ret`
  byte-MATCHES at cl141 /O2 as an empty `try{}catch(...){ Handler(); }` - the
  handler call in the catch funclet makes cl141 reserve the 0x20 shadow space,
  so the EH state word (-2) lands at [rsp+0x20] with a 0x38 frame. An empty
  try/catch with an empty handler only gives `sub rsp,0x18; mov [rsp],-2`.
  Corroborate via .pdata unwind flags (EHANDLER|UHANDLER, __CxxFrameHandler3).
  The same prologue heads many neighbouring functions in this TU.
- **Global-table getters** (0x1415fb6b0 int table at 0x142b9b540 indexed by a
  signed field at +0x1418; 0x141a2b970/+0x141a2b990 stride-0x18 entries at
  0x142d4e0b0, fields +4/+0): relocation-only `lea rip` at first_diff 0xa,
  all instructions identical. Stock oracle is weak/faults here (index field
  at +0x1418 is outside its 0x800 buffer; entry getters get index 0 only) -
  patch both the global table (distinct values) and, in the in-image
  differential, the candidate rel32 to the real global; vary signed indexes
  incl. negatives (-2..7), 8/8.
- **Conditional/swap tail tandems** (0x1419744f0 test+je / add rcx,0x180 /
  jmp handler; 0x1419dd0c0 arg swap + lea rdx,[rcx+0x90] / jmp handler):
  relocation-only jmp rel32 (first_diff 0xd/0xe), stop-at-callee 8/8.
- MATCH shapes: bool pair tested in reverse field order (0x1416cf2c0, source
  order SecondFlag then FirstFlag), copy-out via inner at +0x110 (+0x18/+0x20),
  signed-index 0xb0 entry pointer (imul form), fallthrough-load null getter
  at +0x590/+8, indexed inner field via array at +0x1c8/+0x10.

Verification: `semantic_diff.py` in the roster-N63 workspace (fresh Uc per
run, cand at scratch 0x144000000 with REL32 patched to orig targets, all
GPR/XMM0-3/BUF compared); stock `13-emulate-func.py` outputs recorded in obj/.
