# Roster-N110 notes (12 functions, all 23 bytes)

Slice: 0x1403dba50..0x1404cd9a0. Result: 7 byte MATCH at cl141 (6 at /O2,
1 at /Od home-store), 5 SEMANTIC (3 relocation-only in-image differentials,
2 dead-stack-store collapses) - all differentials 8/8.

## Reusable findings
- **Positive-if flag predicates** (0x140482750 +0xaa/+0xa9, 0x140483800
  +0xa8/+0xa9): `if (Guard != 0) return Second != 0; return false;` emits
  the orig `je false-end` layout; the logically identical negative-if form
  inverts to `jne` + fallthrough-xor (diff@0x7). Polarity of the *second*
  test decides: second test `== 0` (0x140482770) keeps the negative-if form.
- **CMOV dest is the reg field** (0x1404827c0): `0f4cd0` is cmovl edx,eax
  (not eax,edx). Orig layout `mov edx,[+0x328]; cmp edx,[+0x340];
  lea eax,[rdx+1]; cmovl edx,eax; jmp notify` = Next = Cur<Limit ? Cur+1 :
  Cur. The `>=` ternary spelling (`Cur>=Limit ? Cur : Cur+1`) with a local
  Current reproduces the register allocation; the `<` spelling loads eax
  instead (diff@0x1).
- **Virtual slot +0x80 float getter** (0x1404270b0): `ff a0` is jmp [rax+80]
  (tail), not call. Ternary null-guard `Inner ? Inner->Slot16() : 0.0f`
  reproduces the je-to-xorps layout; positive-if form also matches.
- **Dead stack-local zero, table entries** (0x1403dba50/+0x08, 0x1403dbcc0/
  +0x14; addresses in .rdata function tables, no direct callers):
  `sub rsp,0x18; mov dword [rsp],0; mov rax,rdx; mov byte [rdx+off],0;
  add rsp,0x18; ret` collapses to 8B at /O2 for every plain/local/guard/
  try/sret form probed. Verified SEMANTIC like N46: arg pre-filled with
  0xA0|case pattern, rax + arg-object writes equal 8/8, dead [rsp] dword
  disclosed. Stock --seed-args oracle alone is weak here (seed byte is 0).
- **Retained-arg wrapper** (0x1404764b0): `Helper(First,Second); return
  Second;` keeps the call frame at cl141 /O2 (no tail collapse because the
  return value is the retained Second); only the call rel32 differs.
  Hook-skip differential (record calls at 0x1404764d0, skip body) 8/8.
- **Global-init sibling triple** (0x1404cd9a0 + two identical siblings
  right after it): lea-of-global + call + `mov al,1` under a 0x28 frame;
  relocation-only at both displacements, hook-skip 8/8 with rcx=global
  recorded identically.
