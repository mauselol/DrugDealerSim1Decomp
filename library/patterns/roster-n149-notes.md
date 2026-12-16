# Roster-N149 notes (12 functions, all 26 bytes)

Slice: 0x1419e27e0..0x141a44370. Result: 0 byte MATCH (every function contains a
call/jmp rel32, so all are relocation-only), 12 SEMANTIC verified by in-image
differential 8/8 each; all 12 also RELOCATED_MATCH via 21-relocated-match.py.

## /Gs0 probe + tail jmp/call (7x)
26B shape `mov eax,0x28; call __chkstk; sub rsp,rax; <op>; add rsp,0x28; jmp/call rel32`
reproduced exactly at cl141 `/O2 /GS- /Gs0` (probe entry only appears with /Gs0).
Ops observed:
- `lea r8d,[rax-0x26]` = `Target(a, b, 2)` (0x141a32880) - the constant is
  materialized from the known probe size: 0x28-0x26 = 2.
- `lea r8d,[rax-0x27]` = `Target(a, b, 1)` (0x141a35230).
- `lea r8d,[rax-0x18]` = `memcmp(a, b, 0x10)` (0x141a3dbd0, target is the CRT
  memcmp IAT thunk 0x141e3e35c). Only emitted when the result is RETURNED
  (`int F(void* a, void* b) { return memcmp(a, b, 0x10); }`); the discarded
  result form is deleted entirely by cl141 (3B `ret 0`).
- `mov rcx,[rcx+0x18]; jmp` (0x141a362b0), `[rcx+0x28]` (0x141a36a70),
  `[rcx+0x10]` (0x141a44370).
- `call rel32; imul eax,eax,0xd; add rsp,0x28; ret` = `return Compute() * 13;`
  (0x141a3c600) - a non-tail call keeps the probe frame.

## Out-slot store wrappers (5x)
`push rbx; sub rsp,0x20; mov rbx,rdx; call rel32; mov [rbx],rax; mov rax,rbx;
add rsp,0x20; pop rbx; ret` (0x1419e27e0/28c0/2940/2960) matched exactly by
`SubsystemSlot* F(void* world, SubsystemSlot* slot) { slot->Instance = GetSubsystem(world); return slot; }`
- 8-byte struct returns are NOT sret on x64; the hidden-pointer shape here is an
  out-parameter that is also returned (rax=rbx).
- bool compare 0x1419fbc40: `bool F(void* owner, long long v) { return v == GetCurrentValue(owner); }`
  emits call + `cmp rbx,rax` + `sete al` (no movzx).

## Verification recipe (all 12)
Stock oracle faults 8/8: the out-slot group inside the real singleton-init
callee (rip 0x1404f6a8b), the probe group inside __chkstk (rip 0x141e39b1c).
semdiff.py (roster-N149 workspace): candidate window from
21-relocated-match.py `--patched-out --json`, then re-target each REL32 field for
the placement VA (`disp -= CAND_VA - func_VA`; patching at the original VA is
wrong once the candidate is placed elsewhere); fresh Uc per case; __chkstk
hook-skipped by popping the return address; stop-at-callee compares all 16 GPRs
incl rsp; stubbed-callee full run (`mov rax,imm64; ret` at callee entry) compares
rax/xmm0/final rsp/BUF+ARGS writes.
