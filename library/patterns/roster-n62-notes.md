# Roster-N62 notes (12 x 18-byte functions)

Slice: 0x14138a060..0x1415f9710, all size 18 (0x12), no symbols (game code has no RTTI).

## Byte MATCH x10 at cl141 /O2
- Virtual-dispatch wrappers with a CALL frame (not a tail jump):
  0x14138a060 slot+0x648, 0x1415a6ce0 slot+0x628 (callee is a bool getter
  `mov al,1; ret`), 0x1415bb830 slot+0xd30.  Orig:
  `4883ec28 488b01 ff90.. 4883c428 c3`.  A plain wrapper
  `void f(Owner* s){ s->VTable->Slot(); }` tail-calls (10 B), so the frame is a
  control-flow artifact: any explicit branch after the call to the epilogue keeps it.
  `s->VTable->Slot(); goto Epilogue; Epilogue: return;` -> exact 18 B.
  (`do{ call; goto end; }while(0); end:;`, `call; goto ret; ret: return;` and
  `call; if(0){...} end:;` do the same.  __try/__finally is 19 B: it adds a `nop`.)
- Null-guarded byte getters 0x141480a80 (+0x30/+0x35d), 0x141483d10 (+0x28/+0x356):
  match only in positive-first form `if (p) return p->flag; return 0;`
  (early-return `if (!p) return 0;` emits `jne +1; ret` layout, first_diff 0x7).
- Field splitter 0x14140a690: 16-byte {int,int,qword} block copied to three outs
  (out0->rdx, out1->r9, out2->r8); statement order must follow the register order.
- Float setters + virtual tail jump 0x141593910/0x141593a80/0x1415941d0/0x141594250
  (fields +0x10c/+0x110/+0x104/+0x108, all slot +0x3c8): store is `movss
  [rcx+off],xmm1` because the float is parameter POSITION 1 - MS x64 assigns
  register names by parameter position (int regs rcx..r9 and xmm0..3 advance
  independently but the xmm index follows the position of the float among ALL
  params: `(Owner*, float)` -> xmm1, not xmm0). Two float params put the first in
  xmm1 and the second in xmm2 - that was the wrong-ender in the first attempt.

## SEMANTIC x2 (relocation-only, byte_match=no)
- 0x1413f8ad0: `mov [rcx+0x5fc],edx; mov [rcx+0x600],r8d; jmp 0x1412823a0`
  (two int setters + notify tail call).  In-image differential 8/8 with the
  candidate jmp rel32 patched to 0x1412823a0 (scratch 0x144000000, within 2 GiB):
  full run rax/xmm0/buffer writes/regs equal.  Native harness 8/8 (fields, notify
  self pointer).  Stock oracle completes (callee returns rax=case).
- 0x1415f9710: `mov rax,[rip+0x19d6cf9]` (global 0x142fd0410); `test cl,cl;
  je +3; mov eax,[rax]; ret; mov eax,[rax+4]; ret`.  The slot holds garbage at
  rest (non-canonical 0xa350a348a340a338), so seed it with BUF+0x40: in-image
  differential 8/8 over cl=0/1 cases, and the native harness reproduces the
  emulator's rax for every case.  Source form: `if (Select) return
  g_pGlobalData->First; return g_pGlobalData->Second;` with an extern pointer
  global (source-first-if keeps the zero path out of line).

Tools used: ghidra (locked batch), cl141 (/O2 /GS-), ddscheck compare,
unicorn in-image differential, native harness.
