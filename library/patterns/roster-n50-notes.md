# Roster-N50 notes (all 17 bytes)

- 0x1404bc040 byte-prefix form is the early-return `if (CountAt8 <= 1) return 0;`
  (cmp 1 / jg / xor al,al / ret / mov rcx,[rcx] / jmp callee). The `>1` and
  ternary forms flip the layout (jle +8, first_diff 0x5); `<2` emits cmp 2/jge
  (first_diff 0x4). Relocation-only at 0xd; stop-at-ret/callee 8/8.
- Entry fragments 0x140737900 and 0x14077cad0 are relocation-only jne blocks
  (first_diff 0xc): literal `=0` dword stores emit the xor-eax reuse pattern in
  0x140737900 when Field8 is written before Field0 (qword combine if the two
  ints are adjacent). Branch differential (ret vs continuation entry) 8/8 each.
- 0x1406034c0 bool getter carries dead stores `mov edx,eax; mov [rsp+8],rax`
  after the cmp; callers pass only rcx. Stop-at-ret differential (stock oracle
  faults rip=0 from the [rsp+8] sentinel clobber) + harness prove rax&1 only.
- Global clamp 0x14073c1a0 is `return Global <= 1 ? 1 : Global;` (cmovle);
  the `<2` form emits cmp 2/cmovl (first_diff 0x8).
- Four `sub rsp,0x28; mov rcx,r9; call; add rsp,0x28; ret` wrappers
  (0x1406f6470/6540/6760, 0x140775f40) collapse to an 8-byte tail jmp at
  cl141 /O2 (and /O1//Ox); /Od adds home stores. Stop-at-callee shows
  rcx/rdx/r8/r9/rax equal but rsp off by 0x30 - recorded failed/mismatch.
