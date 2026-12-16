# Roster-N43 notes (15-16 byte slice, 11 MATCH + 1 SEMANTIC)

- SSO string-buffer getter 0x141e3f5a0 (15B): `cmp qword [rcx+0x30],0x10; lea rax,[rcx+0x18]; jb ret; mov rax,[rax]; ret`.
  Byte-MATCHES only as `Capacity < 0x10 ? InlineChars : HeapChars` (union at +0x18,
  size at +0x28, capacity at +0x30). The semantically-equal `Capacity > 0xf ? Heap : Inline`
  emits `cmp ...,0xf; jbe` (first_diff 0x4) - arm order controls which compare form cl141 picks.
- Call-and-return-zero wrapper 0x1402479e0: `sub rsp,0x28; call helper; xor eax,eax; add rsp,0x28; ret`
  (helper 0x1405c6430, 107B, returns 1 on its global-zero fast path). Candidate emits identical
  bytes except call disp32 at 0x5. Verified SEMANTIC three ways: stock oracle 8/8
  (rax=0, no writes), C++ harness with stub helper 8/8, in-image stop-at-callee 8/8
  (rcx/rsp-offset equal) + relocated full run 8/8. Slow path (guard global set) unexercised.
- Nested float getters via inner ptr at +0x3b0 (fields +0x12c..+0x154) and indexed float
  getter at +0xf0 all byte-MATCH at cl141 /O2 with the LayoutBeforeX view-struct pattern;
  conditional byte writer 0x1402a0550 (type==9 ? byte+8 : 0) also MATCHes as a void function.
