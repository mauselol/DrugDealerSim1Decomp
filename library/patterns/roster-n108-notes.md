# Roster-N108 notes (22-23B slice)

- Catch_All funclets 0x141e54a10 / 0x141e55720 (22B): MSVC EH catch-all handler
  `mov [rsp+0x10],rdx; push rbp; sub rsp,0x20; mov rbp,rdx; xor edx,edx; xor ecx,ecx;
  call _CxxThrowException-thunk` (no ret). Source form `try { throw 0; } catch (...) { throw; }`
  at cl141 /O2 (protocol flags, no explicit /EHsc needed) emits the funclet in section
  `.text$x` (23B incl. trailing 90 pad), NOT `.text$mn` (the enclosing function) - extract
  `.text$x` for compare/differential. First 18 bytes identical, first_diff 0x12 (call rel32).
  In-image stop-at-thunk differential 8/8 (rcx=rdx=0, rbp=input rdx, stack equal).
- Shuffle-xor tails 0x140012897 / 0x140012917 (23B): mid-function fragments of custom-ABI
  helpers entered at 0x140012890 / 0x140012910 (store xmm via rax cursor, fall through).
  CAREFUL reading `0f c6 e0 8c`: ModRM e0 => reg=xmm4 (dest), rm=xmm0 (SOURCE is the
  intermediate state, not xmm4): `shufps xmm4,xmm0,0x8c`. Modelled as
  `_mm_shuffle_ps(First, State, _MM_SHUFFLE(2,0,3,0))` with __vectorcall 5-vector args;
  best form reassigns the 5th-arg variable in place (22B, first_diff 0x9: MSVC hoists the
  broadcast shuffle, plain ret vs hand-asm repz ret). Custom differential 8/8 but recorded
  failed/custom-ABI per aesni-custom-abi.md precedent.
- 0x14029e1d0: leading `mov dword [rsp+8],0` is a dead second-arg shadow-slot store;
  cl141 /O2 drops it in all plain forms (local-zero, 2-arg, member, /Od all probed).
  Semantic with the shadow write disclosed (seed the shadow qword to make it observable).
- Swap-args call-frame wrappers 0x14033cd10..70: cl141 always tail-jmp collapses
  (14B cand, rsp delta -0x30 orig vs 0 cand at callee) - same SEMANTIC precedent as N51/N13.
