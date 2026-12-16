# Roster-N134 notes (25-byte slice)

Slice: 0x141b1a990, 0x141b39dc0, 0x141b68920, 0x141bec730, 0x141beea90,
0x141c0b140, 0x141c0d5f0, 0x141c41a50, 0x141d23de0, 0x141d23e00,
0x141d4d440, 0x141d5ed00 (all 25 bytes). 7 byte MATCH, 5 SEMANTIC
relocation-only (in-image patched-candidate full-run differentials 8/8
in `semdiff.py` of that workspace; fresh Uc per run, callee/IAT entries
overwritten with `mov rax,imm64; ret` stubs in both runs).

## Shapes
- MATCH at /Od home-store: clear word through inner(+8) 0x141c0d5f0
  (second arg homed but unused), clear bit3 of dword+8 via `&= ~8u`
  (imm8 `83 e0 f7` form) 0x141c41a50, pointer setters +0x40/+0x38
  0x141d23de0/0x141d23e00, pack `(b<<13)|0xc0|a` 0x141d4d440.
- MATCH at /O2: virtual slot +0x48 fill-buffer float getter
  0x141b68920 (frame 0x48: any 24-32 byte local buffer emits identical
  bytes, 40 emits 0x58 frame - buffer size is only frame-pinned);
  multi-store init 0x141d5ed00 (stores in emitted order +0, +0xc,
  +0x38, +0x20, +0x28, +8).
- Relocation-only SEMANTIC: named-field helper+8 (`lea` "lineOrder" +
  call, first_diff 0x7) 0x141b1a990; virtual-slot-1 + `_endthreadex`
  IAT (0xe) 0x141b39dc0; `InitializeCriticalSection` IAT wrapper (0x10)
  0x141bec730; `wcslen` discard IAT wrapper (0x10) 0x141beea90
  (explicit `__declspec(dllimport)` decls needed for ff15 - plain
  `<wchar.h>`/`process.h` forms emit direct e8 calls in the .obj);
  high-nibble signed-char table getter (0x10) 0x141c0b140 - needs
  `(int)(Value >> 0x1c)` cast index for the `cdqe` form (unsigned index
  emits `mov eax,eax`); indexed by bits 28-31 into a 16-entry table at
  0x1428e1fd0 ([0,1,2,3,2,2,0,7,8,8,-1,-1,-1,-1,14,-1]).
