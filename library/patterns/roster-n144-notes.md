# Roster-N144 notes (12 functions, all 26 bytes)

Result: 3 byte MATCH at cl141 /O2, 9 SEMANTIC (patched-cand in-image Unicorn differential 8/8 each, plus stock oracle).

## Byte MATCH
- Count/head predicate 0x14118af70: single expression `Count==0 || (Count>=4 && *Head==Count)` emits the exact je/jl/je layout (26B); the early-return if-chain emits a 28B jne layout.
- Guarded inner +0x328 slot +0x4f0 (slot 158) with `xorps xmm3` (0x14119fa00): third arg is float 0.0f; wrapper forwards arg0/arg1 in rdx/r8 untouched. MATCH.
- Framed vtable slot +0x4b8 call (0x14118bcd0): args (a0,a1,0,byte 0 on stack) emit sub 0x38 / xor r9d / mov byte [rsp+0x20],0 / call [rax+0x4b8]. MATCH only with a UNIQUE target name: naming the target `Slot149` collided with dummy `Slot149()` (overload group reversed by MSVC -> disp 0x4a8); renaming the target `InvokeSlot4b8` landed slot 151 (0x4b8).

## SEMANTIC relocation-only
- Singleton slot +0x40 x5 (0x14118cb90/cbc0/cbf0, 0x141195a50/95d70): `Current=nullptr; if(Flag) Current=Ptr; Current->Slot40(Arg)` emits xor/cmp/cmovne with arg moved rcx->rdx first, first_diff 0x7. Flag dword is 0 in the shipped .data, so the stock oracle faults identically at the vtable load (rip+0x13); seeded differential (flag in [0,1,-1,2,0,0x10000,1,0], ptr=BUF+0x40, fake vtable slot stub) 8/8.
- Framed bool wrappers (0x14118b6c0 +0x320, 0x1412b4f20 +0x350): `return Helper(&field) != 0` with Helper returning unsigned char keeps the sub 0x28 frame and emits test al/setne exactly (first_diff 0xc). Verified stop-at-helper plus full-run with helper stubbed `mov al,imm8;ret` under seeded upper-rax garbage (proves test-al, not test-eax).
- Guarded helper call 0x1411c37a0 (inner +0x20, r9b=1): at /O2 cl141 tail-collapses to an 18B jmp, at /Od it emits 61B home stores, but at /O1 it keeps sub 0x28/call/add/ret and is instruction-identical (first_diff 0x11, call rel32). SEMANTIC 8/8 stop-at-helper + helper-ret full run.
- Float clamp 0x1411feca0 (field +0x10, ceiling global 0x142996418 = 1.0f): negative-or-NaN -> 0.0, else minss with ceiling. Five spellings (guard both polarities, nested ternaries, result-assign, flipped operands) all emit the same 26B swapped-block form (`comiss xmm1,xmm0; ja` over the minss block) vs orig (`comiss xmm0,xmm1; jae` over the zero block) - semantically identical incl. NaN->0 and -0.0 preserved, differential 8/8. first_diff 0xa plus the rip-relative reloc at 0x15.
