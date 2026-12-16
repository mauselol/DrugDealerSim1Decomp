# Roster-N114 notes (12 functions, all 23 bytes)

Slice: 0x14097ce30..0x140e15e30. Result: 6 byte MATCH at cl141 /O2, 6 SEMANTIC
(relocation-only) verified by in-image patched-candidate differentials 8/8.

## Byte-MATCH forms observed
- **Bounded 16-byte pair store** (6 functions, 0x140a66db0/dd0/df0,
  0x140b79910/30/50, limits 1/2/4/3/5/0xb):
  `if (static_cast<unsigned int>(Index) < N) Slots[Index + 1] = Value;` with a
  16-byte POD element and `Slots` a member array emits exactly
  `cmp edx,N; jae +0x11; movups xmm0,[r8]; movsxd rax,edx; inc rax; add rax,rax;
  movups [rcx+rax*8],xmm0; ret` (element stride 16 via `add rax,rax` + scale 8).
  The parameter is a signed `int` (movsxd) but the guard is unsigned (jae).

## Pitfalls / tricks
- **Inline-only members are never emitted**: a member function defined inside
  the class body and never referenced produces an .obj with NO .text at all
  (only .drectve/.debug$S/.chks64). Define it out-of-line (`void C::F(...) {}`)
  to get code. Empty .text$mn extraction then silently yields a 0-byte cand.bin.
- `static_cast<unsigned int>(Index) < N` avoids the Q14 redundant-paren flag of
  `(unsigned int)Index < N` and compiles to the same `cmp edx,N; jae`.

## Relocation-only recipe (6 SEMANTIC)
1. Pre-check with `scripts/21-relocated-match.py <exe> <addr> 23 <obj> --json
   <json>`: RELOCATED_MATCH confirms every byte equals the original once each
   REL32 field resolves to the original target (raw cand has disp32=0).
2. In-image differential (fresh Uc per case): map the PE at its VAs, place the
   candidate at 0x144000000 with each REL32 field re-patched as
   `target - (SCRATCH + field_off + bias)` (bias = COFF type value, 4 for REL32),
   run orig at its VA and cand at the scratch VA, compare all GPRs/xmm0/writes.
3. Wrapper forms (0x14097ce30, 0x140ba04b0, 0x140bb9340): stop-at-callee 8/8
   plus a full run with the callee stubbed to `mov eax,imm; ret`/`ret` to cover
   the epilogue (returned rax == rdx / rcx / false).
4. Global getter 0x140b4e220: seed the global qword 0x142f280c8 to BUF+0x100 and
   the flag dword at +4; both setne outcomes covered. The stock oracle is a
   weak oracle here (rcx=BUF -> mode 0 always takes the false path).
5. IAT call + global store 0x140dc4480: patch IAT slot 0x141ea2680 to a
   `mov eax,imm; ret` stub and pre-seed the global 0x142de7dd4; compare rax and
   the stored dword.
6. 0x140e15e30 (2 calls + tail jmp): stub both callees with distinct imm
   returns and stop at the tail target; all regs equal proves both calls ran
   and the jump target is right.

Stock `13-emulate-func.py` behaviour on these: 0x140b4e220 completes (weak),
the other five crash inside the real callees / unresolved IAT stubs
(UC_ERR_WRITE/READ/FETCH_UNMAPPED), so the patched-candidate differential is
the evidence, not the stock oracle.
