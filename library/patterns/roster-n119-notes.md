# Roster-N119 notes (12 functions, all 24 bytes)

Slice: 0x140888300..0x140c31620. Result: 6 byte MATCH at cl141 /O2, 6 SEMANTIC
(5 relocation-only RELOCATED_MATCH + 1 call-frame wrapper collapse) by
in-image patched-cand differentials 8/8 (fresh Uc, cand scratch 0x144000000).

## Reusable findings
- **Address-of-parameter home slot** (0x140a69a60, RELOCATED_MATCH 24B):
  `Dispatch(First, Second, &ThirdValue)` (by-value param) emits the orig
  `mov [rsp+0x18],r8; sub rsp,0x28; lea r8,[rsp+0x40]; call` — the slot is
  r8's home at entry+0x18. Local/struct/array forms store the same effective
  slot but AFTER the sub (`mov [rsp+0x40],r8`, first_diff 0x0).
- **Polarity spelling decides block layout** (both byte MATCH):
  0x140a4fe90 `if ((Flags & 8) != 0) return Alt; return Default;` (`==0`
  spelling swaps blocks, jne vs je); 0x140c27070 `if (FlagByte == 0) { inc }`
  jne-to-return-1 layout (`!=0` early-return + inc fallthrough gives je form).
  Pair with the NextValue load/inc/store form (plain `++Field` emits
  `inc dword [rcx+off]`).
- **Call-frame wrapper that cl141 always tail-collapses** (0x1409a6810):
  orig `sub rsp,0x28; mov rdx,rcx; lea rcx,[rip+global]; call; add rsp,0x28; ret`.
  Void / return-result / variadic-callee / /O1 forms all emit the 15B tail
  `mov rdx,rcx; lea rcx,[rip+..]; jmp`; /Od adds a home store (31B). Verified
  SEMANTIC stop-at-callee 8/8 (rcx/rdx/r8/r9 equal; rsp_delta -0x30 inherent)
  + full-run stubbed-callee 8/8. Stock oracle completes (rax=2).
- **DLLIMPORT IAT winsock** (0x1409848f0): plain `extern "C" __declspec(dllimport)
  int listen(unsigned long long, int)` emits the `ff15` form; RELOCATED_MATCH,
  IAT slot 0x141ea30b8 stubbed differential 8/8.
- 8B-local-at-entry+0x10 lookup buffer (0x14096fc20) RELOCATED_MATCH with a
  plain 8-byte struct local (same family as N113).
