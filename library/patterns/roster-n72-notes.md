# Roster-N72 notes (12 functions, all 19 bytes)

Slice: 0x141bc5a20, 0x141bc6560, 0x141bca2c0, 0x141be0820, 0x141be1920,
0x141bebed0, 0x141c02520, 0x141c06e60, 0x141c06e80, 0x141c08de0,
0x141c09130, 0x141c09b60. 1 byte MATCH, 11 SEMANTIC relocation-only.

## Shapes

- **Home-store call wrapper, no reload (10)**:
  `mov [rsp+8],rcx; sub rsp,0x28; call Callee; add rsp,0x28; ret`
  (0x141bc5a20->0x141bc6590, 0x141bca2c0->0x141bca300,
  0x141be0820->0x141be0840, 0x141be1920->0x141be1940,
  0x141c02520->0x141c02b70, 0x141c06e60->0x141c07be0,
  0x141c06e80->0x141c07bf0, 0x141c08de0->0x141c08e00,
  0x141c09130->0x141c09150, 0x141c09b60->0x141c09b80).
  Key: an explicit `Callee(Self)` at cl141 /Od (and /Os) reloads rcx
  from the home slot ([rsp+0x30] after the sub) = 24B, first_diff 0x9.
  The exact 19B shape comes from `(void)Self; Callee();` with a
  **no-arg callee declaration**: the rcx param is homed at entry
  (unused params are homed at /Od) but never used in the body, so
  there is no reload and rcx passes through to the callee unchanged.
  Relocation-only at /Od (first_diff 0xa, 5/5 insns); /O2 collapses
  to a 5B tail jmp. Flags/forms probed: /O1 /Ox /O2 tail-jmp,
  /Od /Os reload (24B) for void/return-ptr/int-return/variadic-callee/
  member-call forms; only unused-param + no-arg-callee gives 19B.
- **No-arg constant wrapper (0x141bc6560)**:
  `sub rsp,0x28; mov ecx,0x12; call Callee(0x12); add rsp,0x28; ret`
  is exact except call rel32 at cl141 /Od (first_diff 0xa).
- **Two-param home-store getter (0x141bebed0)**: int32 field at +0x3c
  with an unused qword second param (`mov [rsp+0x10],rdx` first,
  then rcx; `mov rax,[rsp+8]; mov eax,[rax+0x3c]; ret`) byte-MATCHES
  at cl141 /Od; a `void*` second param gives the qword home store
  (an int32 param would emit a dword home).

## Verification

`semantic_diff.py` in the roster-N72 workspace: fresh Uc per run,
candidate at unique scratch 0x138000000+idx*0x1000, COFF REL32 (typ 4,
field_off 0xa) patched to the original callee, stop-at-callee
(getter: stop at sentinel return address at [rsp]); 16/16 each
(8 stock-pattern + 8 seed-args), all GPRs + buffer writes equal.
Stock oracle (13-emulate-func.py, plain and --seed-args) crashes for
all 12 as expected: the home store overwrites the oracle's sentinel
qword at [rsp+8], so the wrapper ret chain lands at rip=BUF
(0x200000000 plain / 0x200000060 seed); 0x141bc6560 instead faults
inside the callee chain at rip=0x141e39b1c.
