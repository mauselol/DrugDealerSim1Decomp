# Tail-call adapters (adjust + jmp)

Shapes: `add rcx,imm8; jmp rel32`, `mov rcx,[rcx+off]; jmp rel32`, `mov rdx,[rdx+8]; jmp rel32`.
The pre-jump instruction is byte-identical; the `E9 rel32` is a link-time relocation, so the
unlinked .obj can NEVER byte-match. Verify with an in-image differential instead:

1. Place the candidate's bytes at a scratch VA in the unicorn image, with rel32 relocated to
   the same callee the original jumps to.
2. Hook the callee entry; run original thunk and candidate thunk on the same seeded inputs.
3. Compare callee-entry registers (rcx/rdx/r8/r9/rsp, xmm0-2) and final state (rax/writes/err/rip).

Examples: adjustors `rcx+0x10`, `rcx+0x30`, `rcx = [rcx+0x48]`; destructor forwarders
(`mov rcx,[rcx]; jmp`). If the callee faults under emulation, record failed(blocked) - never
hand-wave it into verified.

Roster-N24 generic recipe (0x1419c1b10, 0x141a21000, 0x141b0fd20, 0x141b10050):
instead of hand-computing rel32, parse the .text COFF relocations of the candidate .obj
(VirtualAddress field offset + symbol name), map each symbol to the ORIGINAL target VA,
and patch `disp = target - (scratch + field_off + 4)` (uniform for `e9 rel32`, `movss [rip+d]`,
`jmp [rip+d]`). Then run the stock 13-emulate-func case setup twice (original at its VA,
candidate at a unique scratch VA such as 0x150000000+idx*0x1000) and compare every GPR/XMM at
the thunk's final jmp plus the outcome fields (rax/xmm0/writes/err/rip). All 4 matched 16/16
runs (8 cases x stock/seed-args); the stock oracle alone crashes inside the callees.
IAT pitfall: the target is [rip + disp] where rip is the END of the jmp instruction - an
off-by-0x1000 arithmetic slip in the slot VA silently jumps to a different import stub;
confirm by reading the slot qword inside the emulator.

Unicorn scratch-reuse pitfall (roster-M4, 0x1408b95f0..0x14091da60): when placing successive
candidate thunks at the SAME scratch VA, Unicorn can execute the stale TB cached for the previous
bytes (symptom: candidate "runs" the previous lea-setter and returns to the sentinel, callee hook
never fires). Use a unique scratch slot per function (e.g. `SCRATCH + idx*0x100`); rel32 must then
be computed from that slot. With unique slots, all 12 roster-M4 functions matched the original at
the callee entry / sentinel on 8 seeded cases each.

Stop-at-entry vs callee faults (roster-M3, 0x140596690 et al.): stopping emulation AT the callee
entry (`emu_start(thunk, callee)`) never executes the callee body, so a callee that faults under
the full oracle (import call, bogus-pattern deref) does not block verification - the thunk's whole
behaviour is the register setup + jump, captured exactly at entry. Still record the full-oracle
crash in the row. Same slice, signature diagnostic: a candidate thunk that emits an extra
`mov rdx,rcx` before `lea rcx,[rip+global]` means the one-arg model is wrong - the original
second argument arrives in rdx, i.e. the thunk is `(ignored_rcx, arg_rdx)` and forwards rdx
unchanged; with the two-arg signature the candidate collapsed to the identical 12-byte shape
(0x140596690, only lea/jmp relocations differ).

Roster-N10 (0x1418e3d90..0x1418e5eb0, all 12 bytes): `mov rcx,[rcx+0x110]; jmp rel32`
forwarders, plus sibling setter 0x1418e5ec0 (`mov rax,[rcx+0x110]; mov [rax+0x18],rdx; ret`)
which byte-matches exactly (no relocation). Callee bodies decide arity, not the thunk:
0x1418bce00 (float) and 0x1418bd100..0x1418bd2d0 (bool family) read only rcx, but
0x1418bde80 saves rdx in rdi and 0x1418be060 copies `[rdx]` to `[rcx+0x78]`, so those
two wrappers are two-arg models forwarding rdx unchanged. All collapse to the identical
12-byte shape at cl141 /O2 (only jmp rel32 differs, first_diff 0x8); verified by
stop-at-entry + full-path differentials (8 cases) and the `--seed-args` oracle
(crashes at rip 0x200000260 inside the virtual-dispatch callees; 0x1418be060 completes).

Roster-N2 (0x140978190..0x140978ae0, all 12 bytes): `add rcx,imm32; jmp rel32` / `mov rcx,[rcx+0x1f8]; jmp rel32`
destructor forwarders. Modelling as `(owner, context)` forwarding `context` in rdx to a two-arg
callee collapses to the identical 12-byte shape at cl141 /O2 (`48 81 c1 <imm32>` for `&owner->member`,
not lea; only the jmp rel32 differs, first_diff 0x8). Verified by stop-at-entry differential (8 cases,
regs+writes equal) plus a full-path differential (identical err/rip/rax/writes through the callee on
seeded garbage); full oracle crashes inside the callee bodies as expected.

Roster-N11 (0x1418e61c0..0x141998060, all 12 bytes): nine `mov/add rcx; jmp rel32` forwarders
(first_diff 0x8, prefix byte-identical at cl141), one setter byte-MATCH, plus null-guarded stub
0x141998060 (`test rdx,rdx; jne body; xor eax,eax; ret`, first_diff 0x5). Branch polarity decides
layout: `if (p == nullptr) return 0; return Body(...);` emits `je +3; xor eax,eax; ret; jmp` (13 bytes),
while `if (p != nullptr) return Body(...); return 0;` emits the exact `jne rel32; xor eax,eax; ret`
shape. Differential: case rdx=0 returns rax=0 at sentinel, nonzero stops at body entry with regs equal.
Sibling setter 0x141903d80 (`test dl,dl; sete al; mov [rcx+0x2ae1],al; ret`) byte-matches only with a
`uint8_t` parameter (`value == 0`); a `bool` parameter + `!value` emits `xor dl,1; mov [...],dl` (10 bytes).
Slice-5 tail adapters (all 13 bytes, differ only jmp rel32 at 0x9): `movss [rcx+off],xmm1; jmp notify` float setters (0x1412bae90/0x14130c290/0x14130e590/0x14130e600/0x14130e610 -> 0x1412823a0), `mov r8,rdx; mov edx,3; jmp` (0x141347150 -> 0x141334cb0), `add rdx,0x10; add rcx,0x10; jmp` subobject forward (0x1414137d0 -> 0x14072f000). In-image stop-at-entry differential relocated to each callee: 8/8 regs+writes equal (setters need xmm1 seeded with case*0x1111; std oracle leaves xmm1=0). Plain direct call in C++ tail position emits the identical prefix at cl141 /O2.

Slice-7 notes (all 14B pool size):
- 0x1414a7780 (5th-arg byte fwd): only `uint8_t` callee param emits `movzx edx,byte[rsp+0x28]; mov [rsp+0x28],al; jmp`
  (uint32_t param emits 32-bit store `89 44 24 28`, first_diff 0x5, stack dword differs). Verified SEMANTIC 8/8.
- 0x14137ecd0 (tail with stack buffer): cl141 cannot tail-call with a local buffer needing cleanup at /O2
  (emits sub rsp/call/add/ret, 23B, first_diff 0x2); recorded failed. Relocated-orig control at same scratch passes.
- Call wrappers 0x141352020/0x1413efcc0..cf0 (sub rsp,0x28; call; [xor eax,eax]; add; ret):
  int-return-0 form is 16B vs orig 14B (no xor); still SEMANTIC-verified at callee entry 8/8.
- 0x1414801c0: pool size 14 is entry block only (`test r8b,r8b; jne far body; jmp fallback`); body at 0x14146fd10 is separate. SEMANTIC 8/8 by branch differential.

Roster-N40 (all 15 bytes): six `mov rcx,[rcx+0x110]; movzx edx,dl; jmp rel32` byte forwarders
(0x1418e36b0/36c0/38a0/39c0/5d80/6340): the `movzx` appears only when the wrapper's `uint8_t`
param converts to a wider (`int`) callee param; `uint8_t`-to-`uint8_t` collapses to a bare
12-byte jmp (first_diff 0x7). Stop-at-entry differentials (16 runs: stock pattern with
garbage-high rdx + seed-args) all equal at callee entry. Zero-float sibling 0x1418e4cc0
(`xorps xmm1,xmm1`) is relocation-only at 0xb. Rip-relative global getter 0x1417073e0
(`mov rax,[rip+global]; mov rax,[rax+0xb0]`) verified the same way with the global slot
seeded to BUF+0x100 (COFF reloc field at offset 3). Null-guard polarity sibling 0x141993010
byte-matches only with the `!= nullptr`-first form (`je +5; mov; ret; ret`).

Slice-16 tail-call null-guards 0x141d5d070/0x141d5d400 (17B): `test rcx,rcx; jne +4; lea eax,[rcx+0x21]; ret; mov rcx,[rcx]; jmp rel32`
matches cl141 /O2 in plain `if (Self == nullptr) return 0x21; return Helper(Self->Field00);` form
except jmp rel32 (first_diff 0xd, orig rel 0x0f to 0x141d5d090/0x141d5d420). Plain constant form
still emits `lea eax,[rcx+0x21]` at /O2. In-image stop-at-callee 8/8 (rcx = *buffer pointee, buffer unchanged).
