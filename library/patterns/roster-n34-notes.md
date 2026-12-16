# Roster-N34 notes (14-byte slices, 2026-12-15)

- /Od home-store unsigned-int getters (7): 0x141c57f70 (+0x54),
  0x141c98a20 (+0x18), 0x141cb1500 (+0x48), 0x141cb1ba0 (+0x04),
  0x141cc0370 (+0x5c), 0x141cc11f0 (+0x4c), 0x141cfb260 (+0x40). Shape
  `mov [rsp+8],rcx; mov rax,[rsp+8]; mov eax,[rax+off]; ret`.
  All byte-MATCH at cl141 /Od with a private view struct (u64 fields to
  the 8-byte boundary, then u32 fields to the target); /O2 shrinks to
  4-byte `mov eax,[rcx+off]; ret`.
- /Od home-store bit/shift helpers (3): 0x141d175a0
  (`Value & 0xffffff00u`, unsigned int param),
  0x141d23300 (`(long long)(Value << 8)`, int param: shl eax,8; cdqe),
  0x141d23310 (`(long long)Value << 0x1c`, int param: movsxd rax,[rsp+8];
  shl rax,0x1c). All byte-MATCH at cl141 /Od; the two shift forms differ
  exactly in truncate-then-sign-extend vs sign-extend-then-shift.
- /Od call wrappers (2): 0x141c8c990 -> 0x141bcbcb0 (stock oracle crashes
  UC_ERR_FETCH_UNMAPPED rip 0x2b4881c in the callee chain; the callee is
  itself a wrapper to 0x141bcbc70), 0x141d09ac0 -> 0x141d09940 (stock
  oracle completes rax=0x143019501, writes=[]). /Od candidate first_diff
  0x5 (call rel32 only); in-image stop-at-callee differential 8/8 and
  full-path differential 8/8 each at unique scratch slots
  (0x150000000 / 0x150001000).
