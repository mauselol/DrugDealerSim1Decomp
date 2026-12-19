# Roster-N217 notes (12 x 30-byte Slate subobject copy-assign wrappers, 2026-12-17)

Same shape as roster-N215/N213: `push rbx; sub rsp,0x20; mov rbx,rcx;
add rcx,<imm32>; call rel32; mov rax,rbx; add rsp,0x20; pop rbx; ret`.
Free-function form `(Self, const T& Source)` with
`*(T*)((char*)Self + OFF) = Source; return Self;` at cl141 /O2 /GS-:
raw first_diff 0x11, 9/9 insns identical-in-order, RELOCATED_MATCH all 12,
in-image Unicorn callee-entry hook-skip differential 8/8 each
(semdiff.py: rcx=Self+OFF, rdx=Source, rsp_delta=-0x30 at callee entry;
final rax/rsp/GPRs and buffer writes equal). Stock oracle crashes inside
the callee on raw-int rdx, as expected.

Addresses / offsets / callees:
- 0x14081c740 +0x4e0, 0x14081ca20 +0xd90, 0x14081cdb0 +0x638,
  0x14081d270 +0x98 -> 0x14032eda0 FSlateBrush::operator=
- 0x14081ca40 +0xe18, 0x14081cb50 +0x4f8, 0x14081cfa0 +0x4d0
  -> 0x14032ee60 FSlateColor::operator=
- 0x14081cb10 +0x4f8 -> 0x1407b8ee0 (composite: four FSlateBrush members
  at +0x8/+0x90/+0x118/+0x1a0, then scalars at +0x228..+0x274; unidentified)
- 0x14081cb30 +0x328 -> 0x1407b92a0 (composite: nine FSlateBrush members
  at +0x8+k*0x88 up to +0x448; unidentified)
- 0x14081cfd0 +0x280, 0x14081cff0 +0x800, 0x14081d010 +0x9e8
  -> 0x1407b96c0 (composite: FSlateFontInfo at +0x8, FSlateColor at
  +0x60/+0xa0, scalars +0x88/+0x90, FSlateBrush at +0xd8/+0x160;
  unidentified)

Owner class still unidentified (Q4/Q5 debt on the cast form); composite
callee class names are placeholder debt pending reflection/RTTI evidence.
