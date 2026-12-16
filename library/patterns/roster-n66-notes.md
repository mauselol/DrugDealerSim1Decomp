# Roster-N66 notes (all 19 bytes)

- 10 tail-jmp forwarders (0x14091e8d0..0x140968dd0): prefix byte-identical at cl141 /O2,
  first_diff 0xf (jmp rel32 only). `&Owner->Inner->Target` emits
  `mov rcx,[rcx+off]; add rcx,imm32; jmp`; pair forwarders emit `add rdx,imm` before
  `add rcx,imm` naturally. Verified SEMANTIC by in-image patched-candidate stop-at-callee
  differential 16/16 each (8 stock + 8 seed-args); stock oracle crashes in callees.
- 0x1409d56a0 SetMode24 byte-MATCHES exactly only as
  `int Value = Enabled; if (Enabled != 0) Value = 4;` (test edx; mov eax,4; cmove eax,edx;
  cmp/je guard-store at +0x24). The seemingly equivalent
  `Value = 4; if (!Enabled) Value = Enabled;` emits `cmovne edx,eax` + edx compare/store instead.
- 0x140a02f20 IsGlobalReady: early-null form (`if (!Self) return false; return G != 0;`)
  emits the original jne-to-cmp layout; relocation-only rip-relative global byte at
  0x142f9cb82 (first_diff 0xa). SEMANTIC 18/18 with global byte patched 0/1/0x80/0x7a.
