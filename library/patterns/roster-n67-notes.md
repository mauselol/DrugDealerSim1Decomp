# Roster-N67 notes (12 functions, all 19 bytes)

Slice: 0x140a20630, 0x140a20bb0, 0x140a22fb0, 0x140c82860, 0x140d71080,
0x140e51060, 0x141023390, 0x1410235d0, 0x1410254e0, 0x141025570,
0x141052820, 0x1410caf20. 2 byte MATCH, 10 SEMANTIC.

## Shapes

- MATCH: conditional dirty-flag setter at +0x648/+0x37 (0x140a20630) and
  inner-at-+0x580 virtual slot-8 tail call with edx=1 (0x140d71080), both
  exact at cl141 /O2.
- Relocation-only (identical-in-order, first_diff at disp32): global-byte
  gate (0x140a20bb0, 0xa), tail-jmp subobject forward +0xf0 (0x140a22fb0,
  0xf), global clamp (0x140c82860, 0x7), global fn-ptr tail dispatch with
  r8=500000000 (0x140e51060, 0xf; cl141 emits the same `jmp [rip+slot]`),
  and call-frame `!Callee(rcx,rdx)` wrapper (0x1410caf20, 0x5).
- Entry fragments (19B entry block `mov rcx,[rcx+off]; test; jne cold`
  + `xor al,al; ret`, body in a cold block): 0x141023390 -> 0x1409083d0,
  0x1410235d0 -> 0x1409084c0, 0x1410254e0 -> 0x1408f1930,
  0x141025570 -> 0x1409709c0, 0x141052820 -> 0x14091f820. Modelled as the
  full contiguous function from entry+continuation disassembly; verified
  SEMANTIC by in-image full differential (orig entry+cold body vs patched
  candidate at scratch), 8/8 (10/10 guard matrix for 0x141052820).

## Findings

- Clamp form: `return Global <= 3 ? Global : 3;` at cl141 /O2 emits the
  orig `mov eax,3; cmp [rip+G],eax; cmovle eax,[rip+G]; ret` (0x140c82860).
  The `< 4` formulation emits cmp-imm/cmovl (20B) instead.
- Global-byte gate layout: early-return form
  `if (Anchor == nullptr) return false; return GlobalByte != 0;` emits the
  orig jne-over-xor/ret layout (0x140a20bb0); the `!= nullptr`-first form
  mirrors to je (first_diff 0x3).
- REL32_1 patch adjustment (typ 5): for `cmp byte [rip+disp],imm8` the
  disp field is followed by the imm8, so in the scratch differential use
  `disp = target - (scratch + field_off + 5)` (one less than the REL32
  formula). Evidence 0x140a20bb0: +4 formula 5/8 (reads byte at G+1),
  adjusted formula 8/8 with the global byte patched 0/1/0x55/2.
- 0x141023390 body normalizes the slot result (`test al; je 0; mov al,1`):
  `return Target->Slot010() ? true : false;` at cl141 /O2 emits the
  call-frame + test/setne form (51B) instead of the bare tail-jmp that a
  direct bool return gives.
- 0x1410235d0: counted-pair guard sequence in the cold body (ref208 null,
  object210 null, count<=0, increment count at object+8, call with global
  from slot 0x142efd860 and stack pair). Stop-at-callee compares rcx and
  the rdx pointee pair only (rax/r8 are caller-saved scratch at entry);
  a full run with the callee stubbed to `mov al,imm; ret` compares the
  real return byte and the increment write. 8/8 both modes.

Verification: `semantic_diff.py` in the roster-N67 workspace (fresh Uc
per run, unique scratch VA per function, reloc types 4/5 patched to the
original targets, full BUF snapshots compared); stock
`13-emulate-func.py` plain (and --seed-args where pointers are
dereferenced) outputs saved in obj/*.oracle*.txt.
