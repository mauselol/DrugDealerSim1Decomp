# Call-forwarder wrappers (home rcx, call no-arg, ret) - 19 bytes /Od

Shape (cl141 /Od, /GS-):
```
48 89 4c 24 08          mov [rsp+8], rcx      ; home this/self
48 83 ec 28             sub rsp, 0x28
e8 xx xx xx xx          call rel32             ; no-arg callee
48 83 c4 28             add rsp, 0x28
c3                      ret
```

Source pattern:
```cpp
void Target(void);
void Wrapper(void* Self) { (void)Self; Target(); }
```

Evidence (roster-N73, all 19B, cl141 /Od, 5/5 instructions identical, only rel32 differs):
- 0x141c43ad0 -> 0x141c43af0 (orig e8 12 00 00 00)
- 0x141c44340 -> 0x141c44360 (12 00 00 00)
- 0x141c462b0 -> 0x141c462d0 (12 00 00 00)
- 0x141c468b0 -> 0x141c468d0 (12 00 00 00)
- 0x141c46d40 -> 0x141c46d60 (12 00 00 00)
- 0x141c4efa0 -> 0x141c4f0a0 (f2 00 00 00)
- 0x141c58820 -> 0x141c58840 (12 00 00 00)
- 0x141c6b460 -> 0x141c6b4c0 (52 00 00 00)
- 0x141c7c070 -> 0x141c7cb10 (92 0a 00 00)
- 0x141c859a0 -> 0x141c862a0 (f2 08 00 00)

Notes:
- /O2 tail-calls to `e9 rel32` (5B) - wrong shape. /Od without ignoring rcx reloads it (24B).
- Byte-match impossible from .obj (call rel32 is a relocation). Compare shows first_diff=0xa (rel32).
- Unicorn in-image: targets ran fine with --seed-args; wrapper emulation crashed UC_ERR_INSN_INVALID at rip=0x200000060 (oracle stack/return layout issue when wrapper calls into complex target) - semantic blocked, structural match documented.

Roster-N78 update (12x 19B, same shape, cl141 /Od, first_diff=0xa, 5/5 insns):
0x141d3fbd0->0x141d401c0, 0x141d3fbf0->0x141d401d0, 0x141d43d80->0x141d43da0,
0x141d58ce0..0x141d58de0 -> 0x141d58e00..0x141d58e80 (step 0x10).
All callees are trivial `lea rax,[rip+disp]; ret` (8B) returning a .data-BSS
address (0x1430196b1..0x143019718). Stock 13-emulate crashes on wrappers
(home store overwrites oracle sentinel at [rsp+8], rip=BUF), but a correct-stack
in-image differential (only [rsp]=sentinel, [rsp+8]=0 home slot) running the
FULL path orig vs cand patched rel32->callee at scratch passes 8/8 each:
rax=callee lea target both, rcx/rdx/r8/r9/rsp/xmm0, writes=[], stack frame
(incl home=BUF) equal at sentinel. So N73 "blocked" was the stock oracle's
stack layout, not the wrappers; trivial lea callees allow full-path semantic.

## Hook-based differential (controller, verified recipe)
When the stock oracle hits UC_ERR_INSN_INVALID on the wrapper (rip=0x200000060), emulate the ORIGINAL at its real VA with a code hook at the call target that records rcx/rdx/r8/r9/rsp and forces return to the instruction after the call. For the CANDIDATE .obj, read its COFF REL32 relocation, patch the rel32 to the SAME target VA placed at a scratch address, and hook identically. Compare recorded registers + final state for 8 seeded cases. Both sides must show the same trace -> SEMANTIC verified (byte_match=no).

Slice-22 (20B): slot54/65/67 void vcall+null form and fwd+return0 form gain extra xor eax,eax vs orig in 0x28-frame wrappers (first_diff 0x1b); and-mask candidate for xor-al mask (0x1402c7a20) is full-path semantic-equal. Stop-at-slot needs stub clear of the vtable slot it targets.
