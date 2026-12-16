# Roster-N107 notes (12 functions, all 22 bytes)

Result: 2 byte MATCH at cl141 /O2, 10 SEMANTIC (byte_match=no), all differentials 8/8
(`obj/semdiff.py` in that workspace; fresh Uc per run, cand at 0x160000000).

## Byte MATCH
- Flag setter 0x141de06c0: null guard, byte +0x25f == 0x10 then `or dword +0x15c,0x10`.
- Table dispatch 0x141e01300: table ptr at +0x438, slot +0x40 loaded into r9 —
  only a 3-arg function-pointer signature (`Fn(Self,Arg2,Arg3)`) makes cl141 pick
  r9 as the jmp temp (2-arg uses r8, 4-arg uses r10). `if (Fn) return Fn(...);
  return nullptr;` gives the je-over-jmp layout exactly.

## SEMANTIC
- Bool-out wrapper 0x141e17330: a plain `bool Local; Callee(a,b,false,&Local);`
  emits `sub rsp,0x28; lea r9,[rsp+0x40]` exactly (local at entry+0x18), while a
  16-byte array local emits sub 0x38/lea+0x20. Relocation-only (call disp 0xd),
  stop-at-callee 8/8 with no excludes.
- Catch-all funclets x6 (0x141e53900..0x141e53e40): the establishing source
  `try { Op(Self); } catch (...) { throw; }` at /O2 /EHsc emits the funclet in
  `.text$x` byte-identical except the call rel32 (first_diff 0x12) to the
  _CxxThrowException helper 0x141e3e386; the extracted section is 23B including
  the trailing nop at +0x16 that lies outside the 22B slice in the original too.
  Stop-at-helper differential 8/8 (rcx=rdx=0, rbp=rdx-in, stack home store equal).
  Extract the `.text$x` section, not the `.text$mn` main body.
- Retained-arg helper (0x141e51110): cl141 collapses
  push rbp/sub 0x20/mov rbp,rdx to sub rsp,0x28 (same rsp delta at callee);
  SEMANTIC stop-at-helper (rbp transient disclosed) + full run 8/8.
- Chkstk probe fragment 0x141df86e0: same recipe as N102/N103 (chkstk hook pops
  return address, rax dead because body writes mov eax,0x20 first).
