# Roster-N99 notes (12 functions, all 22 bytes)

Result: 6 byte MATCH at cl141 (19.16.27054) /O2, 5 SEMANTIC relocation-only (patched-cand in-image Unicorn differential 8/8 each), 1 honest failed (codegen framing, see below).

## Byte-MATCH forms
- Store -1 qword +0x2788 / dword +0x2790 (0x140a12210), flagged float getter byte +0xd76==1 -> float +0x11a4 else xorps 0 (0x140bd6070; Ghidra's undefined4 return is really the xmm0 float).
- Indexed 0x90-entry getters at +0x1d0/+0xa40/+0x920 (0x140c52580/a0/c0): embedded `FEntry90 Entries[1]` + `&Entries[Index]` with int index emits the exact movsxd/lea rax+rax*8/shl 4/le+add pattern.
- Optional-int copy (0x140eeb7c0): dst presence byte cleared first, conditional dword copy + presence=1, returns dst.

## SEMANTIC relocation-only
- Lookup predicates (0x1409ae830/850/890/950): `mov ecx,[rcx]; call 0x140998550; cmp eax,3/1/2; setge` and `cmp eax,2; setle`, first_diff 0x7, instructions identical 7/7. Differential stubbed the callee to {-2,-1,0,1,2,3,4,10}: thresholds >=3/>=1/>=2/<=2 all confirmed 8/8. Stock oracle completes through the real callee (rax=1 for the >= forms, 0 for <=2, no writes).
- Vtable install + conditional flag clear (0x140edf260, lea rip->[0x14225e080], first_diff 0x3): direct field store makes cl141 hoist the `cmp byte +0x28` before the lea (first_diff 0x0); routing the store through a local `unsigned char** Slot = &Self->VTable10; *Slot = Table;` restores the orig lea/store/cmp order. Differential patched lea disp to the same table, flag seeded 0/1: 8/8 rax/writes.

## Honest failure
- Invoke inner slot +0x10 at +0x17be0 (0x1409d0350): orig is framed `sub rsp,0x28; add rcx,0x17be0; mov rax,[rcx]; call [rax+0x10]; add rsp,0x28; ret` (22B) but every plain cl141 form (~24 probed: free/member/virtual/dtor/ctor/try/SEH/manual vtable/memptr/lambda/returns) sibling-calls to 14B `add; mov; call [rax+0x10]` with no ret in .text$mn, or adds an instruction (bool-true 24B, SEH 24B). Stock oracle faults (offset > BUF); custom differential 8/8 equal at callee (rcx=BUF+0x17be0) but framing is not relocation-only, so recorded failed/mismatch.
