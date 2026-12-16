# Roster-N162 notes (12 functions, all 27 bytes)

Slice: 0x140a139c0, 0x140a14c50, 0x140a90b30, 0x140d39a10, 0x140d39a30,
0x140d3e590, 0x140d521d0, 0x140d53df0, 0x140da85d0, 0x140da85f0,
0x140da8610, 0x140da8630. 5 byte MATCH, 7 RELOCATED_MATCH (+ in-image
differential 8/8 each).

## Shapes

- MATCH at cl141 /O2: selector getter `if (A == B) return P0; return P1;`
  (0x140a14c50 - the cmp loads +0xe8 into eax first even though +0x58 is
  written first: operand order is not source order); pair move+clear
  (0x140d521d0 - 16B copy, shared `xor eax,eax` for both source zero stores,
  return dst); virtual slot-0 invoke + return rdx (0x140d39a10/30 - rdx is
  parked in rbx across the call, `mov rax,[rcx]; call [rax]`).
- Descriptor init 0x140d53df0 MATCH only as
  `Mode=1; Size=0x18; memset(&First,0,16); return Self;`: plain
  `First=0; Second=0;` stores let cl sink the +4 imm store after the
  `mov rax,rcx` return move (first_diff 0x8); the memset expansion keeps both
  int stores first. Source reordering of the two int stores does not fix it -
  only the memset form.
- Relocation-only (call/jmp/rip rel32): 0x140a139c0 (guard + tail call,
  rcx=[OWN+0x28]+0x440 at callee), 0x140d3e590 (call then tail jmp, same
  owner forwarded), 0x140da85d0/f0/610/630 (call helper 0x140d71080 =
  roster-N67 CallInnerSlot008WithOne, then `mov rdx,[rax]; jmp [rdx+slot]`
  for slots 0x48/0x40/0x30/0x38), 0x140a90b30 (global byte gate).

## Findings

- When `21-relocated-match.py` says RELOCATED_MATCH, the patched bytes ARE
  the original bytes, so an emulation differential of the patched bytes is
  tautological. For a genuine behavioural check, re-target the RAW candidate
  relocations to the scratch VA: `d_scratch = d_patched - (scratch - orig_va)`
  (the REL32 type bias cancels), then run orig at its VA and cand at the
  scratch VA and compare observables. semdiff.py in this workspace does that
  for kinds global / tail1 (stop-at-callee), call2 (hook-skip first callee,
  stop at tail callee) and vtail (crafted helper chain: owner+8 -> helper ->
  inner vtable slot 8 stub returns a target object -> stop at target slot).
- 0x140a90b30 stock oracle is a weak oracle: the global is zero at rest so
  all 8 cases return 0; only the seeded differential (global 0/1) is
  evidence for the address identity.
