# Roster-N121 notes (24-byte slice)

Slice: 0x14104c5c0, 0x1410c55d0, 0x1411caa30, 0x1411f4320, 0x141264b50,
0x141269850, 0x14129d590, 0x1412a1560, 0x1412bc590, 0x1412e5190,
0x1412e5990, 0x14130e130 (all 24 bytes). 5 byte MATCH, 7 SEMANTIC
(in-image differential 8/8 in `semdiff.py`; fresh Uc per run, cand at
scratch 0x150000000, rel32/rip fields patched to the original targets).

## Shapes
- MATCH: embedded-subobject virtual call + constant return (0x1411f4320,
  `add rcx,0x5c8; mov rax,[rcx]; call [rax+0x18]; mov al,1` — embedded
  member must be a non-pure-declared virtual skeleton, pure virtuals make
  the owner abstract); pointer-returning virtual slot 202 (+0x650) with
  `!= nullptr` conversion (0x1412a1560, note 0x650/8 = 202, not 208);
  single 48-byte aggregate assignment (0x1412bc590, movaps xmm0/xmm1/xmm0
  to +0x10/+0x20/+0x30); flag predicate in early-return-false form
  (0x1412e5190); changed-value setter (0x14130e130).
- Relocation-only (identical-in-order): jne-to-shared-continuation entry
  fragments 0x14104c5c0 (store +0x128, inner +0x138) and 0x14129d590
  (lea vtable + inner +0x18) — model the fragment as `if (inner)
  Continue(inner, ...)`; hook-stop at the continuation entry (or sentinel
  on the null path) 8/8. 5-arg dispatch with lea r9,[rcx+0x10] + xmm3 to
  the stack arg (0x1411caa30) — the wrapper's 4th arg is the float, the
  callee's 5th; stop-at-callee compares xmm regs + [rsp+0x20] dword.
- Local-copy wrapper (0x1410c55d0): orig hoists `mov [rsp+0x10],rdx`
  above `sub rsp,0x28`; cl141 /O2//O1//Ox stores after the sub at the
  same effective address. /Od adds home stores. SEMANTIC via
  stop-at-callee (pointee qword + stack local + rsp all equal).
- Disclosed collapses: void virtual forwarder slot +0x3c0 with
  (true,false)/(false,false) flags (0x141264b50/0x141269850) and the
  3-arg global-table forwarder (0x1412e5990) keep a 0x28 call frame in
  the orig but cl141 /O2 always tail-jmps (probes: int/bool return
  discard, RAII guard, try/catch, /EHsc — all collapse or add EH state).
  SEMANTIC via stop-at-slot/callee (args+BUF equal, rsp_delta -0x30
  disclosed) + full run through a mov rax,marker;ret stub (5/6).
