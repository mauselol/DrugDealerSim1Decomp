# Roster-N33 notes (14-byte slices, 2026-12-15)

- /Od home-store getters/return-arg (8): 0x141bc5860 (+0x0 qword),
  0x141bc5990 (+0x8), 0x141bcc140 (+0x10), 0x141bce190 (+0x14),
  0x141bce1a0 (+0xc), 0x141bed440 (+0x30), 0x141bfea70 (+0x38),
  0x141bfc880 (return 2nd int arg; homes edx to [rsp+0x10] before rcx).
  All byte-MATCH at cl141 /Od; /O2 drops home stores (4B getters, 3B return).
- /Od call wrappers (3): 0x141bc5a70 -> 0x141bd0e30 (lea .rdata table;
  stock oracle completes rax=0x1428b8e60), 0x141bcbcb0 -> 0x141bcbc70
  (double; stock oracle crashes rip 0x2b4881c in callee import call),
  0x141bd0d70 -> 0x141bc75f0 (stock oracle crashes rip 0x2b481fc in
  callee chain). /Od cand first_diff 0x5 (call rel32 only); in-image
  stop-at-callee differential 8/8 each at unique scratch slots.
- /O2 setter 0x141bab900 byte-MATCHES at cl141 /O2:
  `movss [rcx+0x44],xmm1; mov [rcx+0x48],r8d; mov [rcx+0x4c],r9d; ret`.
  Caller 0x14042cd30 confirms (xmm1 computed float, r8d=[rax+0x1dc],
  r9d=[rax+0x1e0]). Note hex grouping: `44` REX prefixes are easy to
  misread as disp8 0x44 following the first store.
