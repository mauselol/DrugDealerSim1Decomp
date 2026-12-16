# Roster-N88 notes (12 functions, all 21 bytes)

Slice: 0x140d54220..0x1411755c0. Result: 9 byte MATCH at cl141 /O2, 3 SEMANTIC
relocation-only (IAT call / tail-jmp rel32) verified by in-image differential 8/8 each.

## Byte-MATCH forms observed
- **Four-qword zero init** 0x140d54220: plain field stores `Self->A=nullptr; ...; return Self;`
  emit `33c0; mov [rcx],rax ...; mov rax,rcx; ret`. Sparse sibling 0x1411755c0 zeroes
  +0x00/+0x08/+0x20/+0x28 (untouched gap) with the same xor+rax-reuse.
- **Guarded vtable slot 0** 0x140de2970: `Target=Self->Target20; if (Target) Target->Slot00(1);`
  emits `mov rcx,[rcx+0x20]; test rcx,rcx; je ret; mov rax,[rcx]; mov edx,1; jmp [rax]`
  (`ff20`, no REX.W for slot 0).
- **Vtable slot 0x248 tail jmp** 0x140e68d20: declared a class with 74 plain virtuals
  (slot 0x248 = index 73) and called `Holder->Target20->Slot248(&Arg->Payload10)`:
  `mov r8,rcx; mov rcx,[rdx+0x20]; mov rax,[rcx]; lea rdx,[r8+0x10]; jmp [rax+0x248]`
  with REX.W (`48ffa048020000`) matching exactly. Slot 0 above has no REX.W - the REX.W
  presence follows the disp (imm8 vs imm32) in cl141 output, not a source difference.
- **Two/three-dword copy-out** 0x140e99bb0 / 0x140f41ae0: `Out->X = Self->Pair.X; ...; return Out;`
  with `int` fields emits per-field `mov eax,[rcx+off]; mov [rdx+k],eax`, then `mov rax,rdx`.
- **Null-guarded getters, fallthrough-load form** 0x14101c090/0x141020600/0x141025550:
  `T Result = 0; Inner = Self->InnerNNN; if (Inner) Result = Inner->Field; return Result;`
  at /O2 emits `mov rax,[rcx+off]; test rax,rax; je +8; movzx eax,[rax+off2] (or mov rax,[rax+off2]); ret; ret`
  - the null path is a bare `ret` because eax is already 0 from the tested rax (no xor emitted).
  This is the same fallthrough form recorded in slice-8 and slice-13 notes.

## Relocation-only (SEMANTIC)
- IAT-call bool wrapper 0x140e58030: `extern "C" __declspec(dllimport) void* __stdcall
  wglGetCurrentContext(void); return wglGetCurrentContext() != nullptr;` -> `sub rsp,0x28;
  ff15 <rel32>; test rax,rax; setne al; add rsp,0x28; ret` (21B, first_diff 0x6).
  IAT slot 0x141ea2b48 resolved from PE import hint 350. Differential: patch the slot to
  `mov eax,imm; ret` and the cand call rel32 to the slot; rax compares fully (setne al keeps
  the stub's upper rax bits). Stock oracle crashes UC_ERR_FETCH_UNMAPPED rip 0x2b49de8
  (the file image IAT holds the hint RVA, not a pointer).
- Null-guarded tail forwarders 0x14104d6d0 -> 0x140960f80 (`mov [rcx+0x220],edx; ret`) and
  0x141052140 -> 0x1409632b0 (`+0x224`): source `Target = Self->Owner28->Target120;
  if (Target) Target->SetField220(Value);` emits the `jne rel32; ret` tail exactly
  (first_diff 0x10). Differential: seed [BUF+0x28]=BUF+0x28, [BUF+0x148]=varied target
  (incl. null), edx varied; patch cand jne to the callee; run both to the sentinel and
  compare rax + all BUF writes. Stock oracle `--seed-args` completes and writes at
  target+0x220/+0x224, independently confirming the callee offsets.
