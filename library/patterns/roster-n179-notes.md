# roster-n179 notes (28-byte slice)

All 12 functions are 28 bytes. 5 byte-MATCH at cl141 /O2; 7 are relocation-only
(RELOCATED_MATCH via 21-relocated-match.py + in-image differential 8/8).

- **Virtual-call wrapper + arg return** (0x140d39e90 [this+0x48] slot +8, 0x140d3a140
  [this+0x48] slot +0x40, 0x140d608c0 [this+8] slot +0x40): `Inner->Slot(Arg); return Arg;`
  byte-MATCHES. MSVC saves Arg in rbx across the call, then `mov rax,rbx`.
- **8-byte arg forwarders** (0x140ef7280/0x140fa6a30/50/70/90, all `+0x18`):
  `void* Local = Arg; Sub(&Self->Field18, &Local);` reproduces
  `sub rsp,0x28; mov [rsp+0x30],rdx; add rcx,0x18; lea rdx,[rsp+0x30]; call; add rsp,0x28; ret`.
  Direct `Sub(&Self->Field18, &Arg)` emits the home store BEFORE `sub` at [rsp+0x10]
  (first_diff 0x0), i.e. home-slot spill instead of frame temp.
- **Indexed table getter** (0x140dcf0b0): standalone `Index = (Index == 0x2c) ? 0xb : Index;`
  emits `mov eax,0xb; cmp edx,0x2c; cmove edx,eax` (matches); the `if (Index == 0x2c)
  Index = 0xb;` form emits `cmovne eax,edx; cdqe` (27B). Then
  `(FEntry*)(Base + 0x13e8 + (long long)Index * 0x10)` keeps the 64-bit shl.
- **Tail dispatch slot 0x2b0** (0x140e688b0): a named 87-virtual skeleton gives the exact
  `mov r8,rcx; mov rcx,[rdx+0x20]; mov rax,[rcx]; lea rdx,[r8+0x10]; mov r8,[r8+0x170];
  jmp [rax+0x2b0]` (MATCH).
- **Interlocked global reset** (0x140dc5e20): `_InterlockedExchange(&g, 0); return 0;` emits
  `xor eax,eax; xchg [rip+g],eax; xor eax,eax` (xchg is implicitly locked). RELOCATED_MATCH
  (call + rip global), differential 8/8 with the global seeded per case.
