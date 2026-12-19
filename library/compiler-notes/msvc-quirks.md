# MSVC codegen quirks (observed on this project)

v141 = VS2017 14.16.27023 (`C:\Program Files (x86)\Microsoft Visual Studio\2017\BuildTools\VC\Tools\MSVC\14.16.27023`)
VS2022 = 14.44.35207. The original game compiler is between/older than these in places.

Observed:
- **/Od home stores**: `int f(void* p){return 0;}` at /O2 -> `33c0c3`, original -> `48894c240833c0c3`
  (stores rcx to shadow space). The game built these unoptimized. /Od matches exactly.

## roster-N223 (2026-12-17) — /O1 vs /O2 on null-check field getters
- `0x141a329d0` / `0x141a44410` (14B null-check field getters): `/O2` reorders/schedules differently
  (`test` first, `mov eax,1`/`xor eax,eax` at the end, or `cmp imm0`) and does NOT byte-match.
  `/O1 /GS-` reproduces the original exactly (`mov eax,1; test rcx,rcx; je; mov eax,[rcx+disp]; ret`).
  Evidence: byte MATCH with /O1 /GS- on both; mismatch with /O2 /GS-. (class=utility, verified)
- `0x1410ca170` (`return ptr != 0`, 14B): original uses a home-store form
  `xor eax,eax; cmp rcx,rax; mov [rsp+0x10],rax; setne al; ret` that v141 /O2/O1/Os all emit as the
  smaller `test rcx,rcx; setne al; ret` (7B). Codegen difference — not reproducible standalone.
  (class=utility, failed codegen_difference)

- **and-fold**: `g &= 0` at /O2 (both compilers) -> `c705...c3` (mov [g],0); original keeps
  `8325...c3` (and [g],0). No standards-compliant source reproduces it.
- **mov ecx,-1 vs or ecx,-1**: original uses the 3-byte `or ecx,-1` idiom; cl 19.x emits
  5-byte `mov ecx,-1` for all tested forms.
- **add rcx,-0x28 vs sub rcx,0x28**: both compilers emit `add rcx,-imm`; original used `sub`.
- **REX.W on `jmp [rax+slot]`**: original omits it (`ff a0`), VS2022 adds it (`48 ff a0`).
- **fourth float arg spill**: VS2022 reloads xmm3 from shadow space; original uses it directly.

Lesson: a mismatch at /O2 may be a compiler-version artifact, not a source error. Try /Od
(check with the oracle), then record honestly and move on.

More observed (roster-N24, all 13-byte functions):
- **Positional XMM numbering**: a float argument goes to xmm<argument position>, not to the Nth float
  register. `Callee(Self, g)` with `Callee(F*, float)` emits `movss xmm1,[g]` (g is arg #2);
  `Callee(Self, a, g)` emits `movss xmm2,[g]` even though g is only the 2nd float. Evidence:
  0x141a21000 (`f30f100d...` = xmm1) vs a 3-arg probe (`f30f1015...` = xmm2).
- **Null-guard branch polarity**: `if (p == nullptr) return 0; return p->Field38;` at cl141 /O2
  emits `test rcx,rcx; jne +3; xor eax,eax; ret; mov rax,[rcx+0x38]; ret` (13 bytes) -
  while `if (p != nullptr) return p->Field38; return 0;` emits the mirrored `je +5; mov...; ret; xor eax,eax; ret`.
  So the jne/je opcode is decided by the source form, and the early-return form gives `jne`.
  Evidence: byte MATCH at 0x141a340c0 / 0x141a44420 / 0x141a68b70.

More observed (roster-M2):
- `_InterlockedExchange(&field,1)` at v141 /O2 -> `mov eax,1; xchg [mem],eax` with NO lock
  prefix (xchg is implicitly locked); byte MATCH at 0x1404fcae0 (`b8010000008781a8000000c3`).
- Constant getters with a home store (`mov [rsp+8],rcx; mov eax,imm; ret`, 11 bytes) match
  at /Od and shrink to 6 bytes at /O2: 0x141e4de40 (5), 0x141e4de50 (0x10), 0x141e4de60 (0x30).
- Pointer `+0x90` (144 > int8 max) emits the imm32 `add rcx,0x90` form of the original
  adjust thunk at 0x14029ea30, not an imm8 form.

More observed (roster-N47, 16-byte mirror setters):
- **Reference local pins store/load order**: `unsigned char& b = Owner->Byte48; b = (unsigned char)v;
  if (Owner->Child50) Owner->Child50->Value = v;` emits `mov [rcx+0x48],dl; mov rax,[rcx+0x50]; ...`
  (store before load), while the direct `Owner->Byte48 = ...` form lets both cl141 and cl144 hoist
  the load above the store. Byte MATCH at 0x14104d680 and 11 siblings (see patterns/roster-n47-notes.md).
