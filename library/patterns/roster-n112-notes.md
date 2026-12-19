# Roster-N112 notes (1 function, 23 bytes)

Slice: 0x140545840..0x140601180 (roster-N112). Result: 1 SEMANTIC
(relocation-only, raw compare != MATCH; relocated-match VERDICT
RELOCATED_MATCH; oracle 8/8; harness 8/8).

## Reusable findings
- **Char-compare global-select** (0x140550bf0): `cmp al, 0x33; jz +9;
  movsd xmm0, [rip+x]; ret` / `movsd xmm0, [rip+y]; ret`. Sibling of
  0x140545840 (mode 0x0b -> radians-to-degrees 57.29577791868205). Same
  relocation-only shape (both rip-relative movsd loads, raw .obj disp32=0,
  first_diff 0x9, 8 bytes). Native-layout recipe:
  `(Mode != '3') ? g_OneDouble_142996438 : g_CentimeterScale_14200b620` —
  note the *negated* compare with fallthrough into the special case reproduces
  the orig layout (jz-to-special-branch); the plain positive `if (Mode == '3')`
  form forces the opposite jump direction (first_diff 0x4). Confirmed via
  relocated-match: patched disp32s 0x244583b (→ 0x142996438 = 1.0) and
  0x1abaa1a (→ 0x14200b620 = 0.01), 23/23 bytes identical. Raw compare was
  8/23 bytes differed (disp32=0, expected).
- Harness seed-mode portability: the Unicorn oracle only feeds
  RCX = 0x200000000 (Mode low byte 0 → 1.0), so anchor one explicit-mode
  case (Mode='3' → 0.01) plus the oracle-scheme reproduction in the harness;
  compare both.
