# Roster-N168 notes (12 functions, all 27 bytes)

Slice: 0x141259d50 .. 0x1412e5200. Result: 2 byte MATCH at cl141 /O2, 10 relocation-only
SEMANTIC (in-image differential 8/8 each).

## Byte-MATCH forms observed
- **Null-guarded interface dispatch** 0x141259d50 (`mov r11,r8; test r8,r8; je null;
  mov r10,[r8]; mov r8,rcx; mov rcx,r11; jmp [r10+0x4f8]`): a named vtable skeleton
  (159 plain virtuals, then `virtual bool Slot159(B*, A*, C*, D*)`) + a 5-parameter
  free function `F(A*, B*, Target*, C*, D*)` that calls `Target->Slot159(B, A, C, D)`.
  The number of parameters matters for REGISTER ALLOCATION, not just arg moves:
  3 params -> save in r9, vtable in rax; 4 params -> r10 + rax; 5 params (r9 live,
  one stack arg) -> save in r11, vtable in r10, exactly like the original. If a
  dispatch thunk mismatches only in temp registers, add the forwarded parameters
  one at a time until the allocation shifts.
- **Null-guarded inner flag getter** 0x141281570 (`mov rax,[rcx+0xe0]; test;
  cmp byte [rax+0x83],0x80; jb; mov al,1`): `Inner && Inner->Field83 >= 0x80`
  with `!= nullptr` first. Exact bytes, no relocation.

## Relocation-only (SEMANTIC)
- **Init + tail-forward** (0x1412a0760, 0x1412a6610, 0x1412b65b0, 0x1412b6e60,
  0x1412dd210): `void F(H* Self) { Initialize(Self); Forward(Self); }` emits
  `push rbx; sub rsp,0x20; mov rbx,rcx; call; mov rcx,rbx; add rsp,0x20; pop rbx; jmp`
  - instruction-identical except the two rel32 fields.
- **Init + flag op** (0x1412c6f50 / 0x1412e1f40 `&=~0x20` at +0x7a5,
  0x1412d24e0 `|=1` at +0x679): same frame, flag op after the call.
- **Member vs global compare** 0x1412daff0: `void* Owner = Self->Field10;
  return Owner == GetCurrentOwner();` - a local copy is required to force the
  load BEFORE the call (plain `Self->Field10 == Get()` calls first, first_diff 0x8).
- **Flag + rip-relative global** 0x1412e5200: `(Flags67b & 1) && *g_Counter > 0`.

## Verification recipe (callee-stub differential)
The callees here are deep real functions that fault on a synthetic object, so a
full-path oracle is not usable. Instead, in `differential.py`: hook every callee
entry, record (target, rcx, rdx, r8, r9), force-return by popping the return
address into RIP, and compare orig (at its VA) vs candidate (patched REL32 at a
scratch VA) on all 16 GPRs, the recorded call trace and BUF writes for 8 seeded
cases. Both sides invoke the identical callee targets by construction, so the test
covers exactly the thunk under reconstruction: arg setup, stack balance, flag ops.

## Pitfall: ddscheck compare normalizes memory displacements
Instruction-level compare output (`mov rbx, qword ptr [MEM]`) hides field offsets,
so a wrong struct offset (0x7a4 vs 0x7a5) can still show "8/8 identical
instructions". Always confirm the remaining byte diffs are inside relocation
fields (`check_strict.py`: every differing byte within a COFF REL32 field and
instruction boundaries aligned) and let the differential catch data-offset errors.
