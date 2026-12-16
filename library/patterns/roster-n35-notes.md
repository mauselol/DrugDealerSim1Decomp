# Roster-N35 notes (12 x 14-byte functions, 2026-12-15)

- /Od family confirmed again at cl141: `mov [rsp+8],rcx|ecx; mov eax,[rsp+8]; ...; ret`
  getters/ops match byte-exactly with plain C++ compiled `/Od` (0x141d268a0/e0,
  0x141d27390, 0x141d27400, 0x141d4d490, wrapper 0x141d423b0). `/O2` drops the
  home store (4-9 bytes) - the original TU was built unoptimized.
- **movd NaN materialisation**: `b8ffff8fff 660f6ec0 f30f58c0 c3` (0x141e3de50) is
  reproduced at cl141 /O2 by
  `__m128 v = _mm_castsi128_ps(_mm_cvtsi32_si128(0xff8fffff)); return _mm_cvtss_f32(_mm_add_ss(v, v));`
  (`_mm_cvtsi32_ss` instead emits cvtsi2ss `f30f2ac0`; a plain float NaN constant
  emits `movss xmm0,[rip+const]`).
- **vtable dispatch with extra arg**: `Self->HandlerA0(Self, Arg, Self->ExtraE0)`
  at /O2 emits exactly `mov r8,[rcx+0xe0]; jmp [rcx+0xa0]` (0x141db0900, byte MATCH) -
  arg registers rcx/rdx are already in place, so only r8 is loaded before the tail jmp.
- `value & 0x7fffffffffffffff` -> `movabs rax,0x7fff...; and rax,rcx; ret` (0x141dfa230, MATCH).
- In-image differential script (per-agent workspace `diff_inimage.py`): patches the
  candidate's rel32/disp32 fields to the original targets, runs orig at its VA and
  cand at scratch 0x150000000, compares GP regs + xmm at a stop point (or full run to
  sentinel + .data hash). 8/8 each for 0x141d423b0 (call wrapper), 0x141d5ed20
  (tail adapter to 0x141d5ed30), 0x141e3a584 (InitializeSListHead(&DAT_14301b1b0)),
  0x141e3a780 (SetUnhandledExceptionFilter(0x141e3a790)).
