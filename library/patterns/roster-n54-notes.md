# Roster-N54 notes (12 functions, all 17 bytes)

Slice: 0x14112a040, 0x14112a660, 0x14119a060, 0x1411a3e90, 0x1411a81f0,
0x1411a8af0, 0x1411cdb40, 0x1411cdc20, 0x1411cdeb0, 0x1411d7930,
0x1411e3420, 0x141219c00. 7 byte MATCH, 5 SEMANTIC (in-image differential 8/8).

## Shapes
- **Null-guard tail-call forwarder** (0x14112a040/0x14112a660 at +0x588,
  0x14119a060 at +0x328): `mov rcx,[rcx+off]; test rcx,rcx; jne <handler>; ret`
  is exactly what cl141 /O2 emits for `FSub* s = Self->Sub; if (s) Handler(s, a, b);`
  - the continuation is the handler's entry, so this is a conditional tail call.
  The `jne rel32; ret` layout (not `je; jmp`) comes out automatically; only the
  rel32 relocation differs. Verify by stopping at the handler entry.
- **Two-qword clear** (0x1411a81f0): `Self->Second = nullptr; Self->First = nullptr;`
  (higher offset first in source) emits `xor eax,eax; mov [rcx+0xb8],rax;
  mov [rcx+0xb0],rax; ret` - byte MATCH. cl141 shares the zero register.
- **Active flag + clamped float** (0x1411a3e90): `Self->bActive = 1;` then
  `Self->Speed = (v > 0.0f ? v : 0.0f);` emits `xorps xmm0,xmm0; mov byte [rcx+0x2d],1;
  maxss xmm1,xmm0; movss [rcx+0x10],xmm1; ret` - the float TERNARY (not fmaxf)
  reproduces `maxss xmm1,xmm0` with the constant zeroed by xorps. Byte MATCH.
- **Count-zero + capacity tail call** (0x1411a8af0): `Count = 0;
  if (Max != n) Resize(Self, n);` -> `mov dword [rcx+8],0; cmp [rcx+0xc],edx;
  jne <resize>; ret` (relocation only).
- **Virtual dispatch with pair args** (0x1411cdb40/0x1411cdc20): a real virtual
  call `Self->Slot(p->First, p->Second)` emits `mov r8,[rdx+8]; mov rax,[rcx];
  mov rdx,[rdx]; jmp [rax+slot]` - byte MATCH including the load order. Slot NAMES
  are hex indices: vtable offset 0x240 = index 0x48, so the 73rd declared virtual.
  Getting the count wrong is silent: the disp changes (e.g. 0x390 for index 0x72).
- **Null-guarded inner virtual call** (0x1411cdeb0/0x1411d7930/0x1411e3420,
  slots +8/+0x30/+0x10): `if (Self->Inner) Self->Inner->SlotN();` -> `mov rcx,[rcx+8];
  test rcx,rcx; je +7; mov rax,[rcx]; jmp [rax+slot]; ret` - byte MATCH.
- **Min-clamped global getter** (0x141219c00): `float v = Self->Value;
  return v < gMax ? v : gMax;` emits `movss xmm0,[rcx+0x36c]; minss xmm0,[rip+global]; ret`.
  The in-image differential retargets the candidate disp32 to the real global
  (0.5f at 0x141ec146c here) - easy and strong for globals with a non-zero value.

## Verification recipe used
`semantic_check.py` in the roster-N54 workspace: map the PE at its VAs, run the
original at its VA and the candidate .text at scratch 0x150000000 (COFF REL32
fields patched from the obj relocation table to the original targets), compare
all GPRs, XMM0-3 and buffer writes for 8 cases; stop-at-target (`emu_start(begin,
until)`) when the continuation is a large block that faults on garbage input.
