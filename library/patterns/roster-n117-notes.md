# Roster-N117 notes (12 functions, all 23 bytes)

Result: 3 byte MATCH at cl141 /O2, 9 SEMANTIC relocation-only (patched-cand in-image Unicorn differential 8/8 each).

## Byte MATCH
- Guarded vtable tail jmps: inner at +0x158 slot +0x3d8 (slot 123, 0x14117cee0), inner at +0x328 slot +0x4f8 (slot 159, 0x14119fa20). Real virtual skeleton with slot-index dummy count = slot_offset/8 (0x3d8/8=123, not 247).
- Framed virtual predicate (0x1411a2880): virtual slot +0x2e0 (slot 92) declared returning `int`, outer `return Call() != 0;` emits exact `sub rsp,0x28; mov rax,[rcx]; call [rax+0x2e0]; test/setne; add rsp,0x28; ret`. A bool-returning virtual tail-collapses to 10B instead.

## SEMANTIC relocation-only
- Call-and-return-second-arg (0x1411582e0): `push rbx; sub rsp,0x20; mov rbx,rdx; call helper; mov rax,rbx; ...` first_diff 0xa. Stop-at-helper 8/8 rcx/rdx equal (rsp_delta -0x30) + ret-stub full run rax==rdx 8/8.
- Global singleton slot +0x40 (0x141185940): `Current=nullptr; if(Flag@0x142fbaa18) Current=Ptr@0x142fbaa10; Current->Slot40()` emits xor/cmp/cmovne exact prefix, first_diff 0x4 (rip-rel). Seeded differential: flag=0 identical fault at vtable load (rip_off 0x10), non-zero stops at slot stub rcx=object.
- Float notify setters at +0x23c/+0x240/+0x244/+0x248/+0x24c/+0x250/+0x260 -> notify 0x1412823a0 (0x141221d20/400/b40/b60/c80/c00/ae0): `if (Value == Field) return; Field=Value; Notify(Self);` at cl141 /O2 /fp:fast gives exact 23B prefix, first_diff 0x12 (jmp rel32). /fp:precise adds jp NaN guard (25B); /fp:fast drops it. Differential cases proved the unordered semantics: NaN field or NaN value (either side) hits the je and returns with no write, +0.0==-0.0 returns, unequal stops at notify with the store. Stock oracle completes through real notify writing xmm1=0.0 at the field offset.
