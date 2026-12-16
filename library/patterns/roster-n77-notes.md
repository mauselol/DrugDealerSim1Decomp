# Roster-N77 notes (12 functions, all 19 bytes)

Slice: 0x141d0baf0, 0x141d12660, 0x141d1e2b0, 0x141d1e530, 0x141d268b0,
0x141d273a0, 0x141d273c0, 0x141d273e0, 0x141d2a970, 0x141d2b8a0,
0x141d34f70, 0x141d38530. 2 byte MATCH, 10 SEMANTIC relocation-only.

## Shapes

- **Home-store call wrapper, no reload (10)**: identical to roster-N72
  `mov [rsp+8],rcx; sub rsp,0x28; call Callee; add rsp,0x28; ret`.
  Exact 19B at cl141 /Od only as `(void)Self; Callee();` with a no-arg
  callee declaration (first_diff 0xa, 5/5 insns); /O2 collapses to a 5B
  tail jmp. Callees: 0x141d0bc00, 0x141d1e2d0, 0x141d1e550, 0x141d268d0,
  0x141d27d10, 0x141d27d20, 0x141d27d30, 0x141d2bd20, 0x141d357b0,
  0x141d385b0.
- **Shift/or (0x141d12660)**: `mov [rsp+8],ecx; mov eax,[rsp+8];
  shl rax,0x20; or rax,0x5000500; ret` byte-MATCHES at cl141 /Od as
  `uint64_t F(uint32_t Value) { return static_cast<uint64_t>(Value) << 32 | 0x5000500ULL; }`.
  /O2 emits the 13B home-store-free form.
- **Two-param home-store getter (0x141d2a970)**: int32 field at +0x60
  with an unused `void*` second param (rdx homed first), byte-MATCHES
  at cl141 /Od (same form as N72 0x141bebed0 at +0x3c).

## Verification

`semantic_diff.py` in the roster-N77 workspace: fresh Uc per run,
candidate at unique scratch 0x138000000+idx*0x1000, COFF REL32
(field_off 0xa) patched to the original callee, stop-at-callee
(getter/shift: stop at sentinel at [rsp]); 16/16 each (8 stock +
8 seed-args), all GPRs/xmm0 + buffer writes equal. For the shift,
ecx was varied per case (stock rcx=BUF gives ecx=0, a weak oracle).
Stock oracle (13-emulate-func.py, plain and --seed-args) crashes for
all 12 as expected: the home store overwrites the oracle sentinel
at [rsp+8] (wrappers plain rip=0x200000000 / seed rip=0x200000060;
shift rip=0 from the dword home overwriting the sentinel low dword).
