# Roster-N187 notes (29-byte slice)

12 functions, all 29 bytes. 3 byte MATCH, 9 SEMANTIC (8 of them RELOCATED_MATCH).

## MATCH
- 0x140258d50 `Self->Field48 = Other->VTable[6](Other); return true;` - plain
  indirect vtable call through a `void** VTable` field, no relocation; cl141 /O2 exact.
- 0x140270f00 null-guarded `&Result->Subobject28` - **positive-if form**
  (`if (Result) return &Result->Subobject28; return nullptr;`) matches; the
  `== nullptr` early-return form emits `jne` layout (first_diff 0xd).
- 0x14028ca60 `((Slot28Fn)Self->Subobject30.VTable[5])(&Self->Subobject30); return Arg;`
  - `&Self->Subobject30` becomes `add rcx,0x30` (not lea) because rcx is dead after.

## The "DAT_ global" in these getters is the FP constant pool
Ghidra prints `DAT_141f590fc` / `DAT_141ec146c` as globals; they are MSVC's pooled
float literals in .rdata:
- 0x141f590fc = **512.0f**
- 0x141ec146c = **0.5f**
Writing the literal in source reproduces the exact schedule, e.g.
`return Self->B - Self->A * 0.5f;` -> `movss xmm1,[rcx+A]; mulss xmm1,[rip+0.5f];
movss xmm0,[rcx+B]; subss xmm0,xmm1` (field load first, constant folded into the
mulss memory operand) at 0x140479cb0 / 0x140479cd0. Declaring an `extern float`
instead makes cl141 hoist the constant load first (first_diff 0x3).

## Codegen quirks
- Two adjacent dword zero stores merge into one qword store through a zeroed
  register: `Self->A = 0; Self->B = 0;` -> `xor eax,eax; mov [rbx+0x328],rax`
  (0x140469650). A single `void* = nullptr` store instead emits `mov qword [mem],0`
  (31 bytes) - the merged pair form is what matches.
- `ntohs` wrapper: returning `u_short` tail-jumps to the IAT (`jmp [rip+__imp_ntohs]`,
  18 bytes); returning `unsigned int` keeps the frame and `movzx eax,ax`
  (0x1403bfa60) - the wider return type is why the original has `sub rsp,0x28`.
- Clamp `[0,512]` (0x1403ac870): the original's `comiss v,0; jae min-block` layout
  twice-return shape is reproduced (except the zero copy) by
  `while (!(v >= LowerBound)) return LowerBound;` with a named bound; plain
  `if (v < 0.0f) return 0.0f;` emits `comiss 0,v; jbe` (first_diff 0xd). The zero
  return keeps the bound in xmm1 and copies it (`movaps xmm0,xmm1`) where cl141/144
  rematerialise `xorps xmm0,xmm0` - 26/29 bytes, codegen-only, verified semantically.

## Verification recipe (in-image differential at the SAME VA)
For relocation-only functions: patch the candidate .obj's REL32 fields to the
original targets (`21-relocated-match.py --patched-out`), then run original vs
patched candidate placed at the *same VA* under Unicorn, fresh `Uc` per run, same
buffer/args: globals, IAT slots and call targets resolve identically so no
re-targeting is needed. Add per-case pokes for edge values (NaN/inf/negative) and
record skip/stop events (`UC_HOOK_CODE`) for forwarders: stop-at-callee compares
rcx/rdx/r8/r9/rsp/stack window, skip-hook records call args then returns rax=0.
IAT callees can be stubbed by patching the slot to a scratch stub (ntohs:
`movzx eax,cx; rol ax,8; ret`). Negative control: corrupt one branch byte in the
patched candidate and confirm the differential fails - proves the comparison is
sensitive. Stock 13-emulate-func oracle crashes for all call/thunk cases here
(UC_ERR_READ/WRITE_UNMAPPED in the callee); it completes for the pure float
getters.
