# roster-N155 notes (26-byte slice, all /Od home-store forms)

12 functions, all 26B, all cl141 /Od (the /O2 forms drop home stores and shorten:
7B setters, 14B ctors, 10B call wrapper, 23B double convert).

- **Byte MATCH (4)**: byte setters to +0x148/+0x15d/+0x15c/+0xe8
  (0x141c73fc0, 0x141c73fe0, 0x141c741c0, 0x141c8f6b0) - exact 26B at /Od.
- **SEMANTIC relocation-only (8)**, in-image differential 8/8 each
  (semdiff.py: cand bytes placed at 0x160000000, disp32 patched to the orig
  target, orig run from the mapped image; regs+writes+xmm0 compared):
  - 6 empty ctors (vptr lea + trailing reload distinguishes ctor 26B from the
    21B dtor form): UnicodeMatcher 0x141c4bc10, FieldPositionHandler
    0x141c74b50, ByteSink 0x141c9a920, CollationKeys::LevelCallback
    0x141c9b0e0, TextTrieMapSearchResultHandler 0x141cc3ae0, CESink 0x141d0b540.
    Cand is a generic empty class ctor - all 6 emit identical .obj bytes,
    differing only in the lea vftable rel32 (first_diff 0xd).
  - Call wrapper 0x141c4b6a0: `Target(0, Self)` framed call (sub 0x28, kept at
    /Od where /O2 tail-collapses), stop-at-callee hook; first_diff 0x11.
  - ConvertDayCountToMillis 0x141c8dff0: `(Value-2440588) * global double`
    (global at 0x1428fa370 = 86400000.0); first_diff 0x15.
- Stock oracle (13-emulate-func.py) faults on all 8 semantic ones exactly as
  the home-store sentinel-clobber pattern predicts: ctor UC_ERR_WRITE_UNMAPPED
  rip 8589934594, dbl UC_ERR_FETCH_UNMAPPED rip 0, call UC_ERR_FETCH_UNMAPPED
  rip 45397446 (into callee) - re-confirmed fresh on 3 representatives.
- Lint: LINT OK on all 12 (Q5 FLAG debt only, private ICU/placeholder types).
