# Byte-match getters (one load + ret)

Shape: `mov rax|eax|eax-zero-ext, [rcx+off]; ret` (field getter), or `lea rax,[rcx+off]; ret`
(subobject getter). These match byte-exactly with v141 `/O2 /GS-` when the offset fits in imm32.

Examples observed (orig = cand, MATCH):
- `488b81a8000000c3` - mov rax,[rcx+0xa8] (GetFieldA8)
- `f30f1081a8000000c3` - movss xmm0,[rcx+0xa8] (float getter, 9 bytes)
- `f20f1081e8000000c3` - movsd xmm0,[rcx+0xe8] (double getter)
- `0fb681a1000000c3` - movzx eax,byte [rcx+0xa1] (byte getter)
- `488d8160010000c3` - lea rax,[rcx+0x160] (subobject getter)

C++ recipe:
```cpp
struct FLayoutView { void* VTable; /* named fields at their real offsets */ long long Value; };
long long GetValue(const FLayoutView* Self) { return Self->Value; }
```
Notes:
- declare every field by name at its real offset (Q4/Q5); private view struct = Q5 debt only.
- one-load functions almost always match; if not, check /Od (home store) and section flags.
- Slice-10 (all 15 bytes, /Od home-store `mov [rsp+8],rcx; mov rax,[rsp+8]; <op>; ret`):
  signed-int getter 0x141c40c40 (+0x70, movsxd), qword getters 0x141c57b80 (+0x50),
  0x141c5e7c0 (+0x20), 0x141c5eb30 (+0x10), byte getters 0x141c5e7b0 (+0x2c),
  0x141c741e0 (+0x10), address getters 0x141c42f80 (+0x78), 0x141c725e0 (+0x18),
  0x141c8c350 (+0x1a), 0x141c8cb20 (+0x14), 0x141caa0e0 (+0x35) — address form is
  `add rax,imm8` at /Od (not lea), matched via `&Self->FieldXX` with byte fields at
  unaligned offsets (e.g. `&Field19 + 1` for +0x1a). Constant-return 0x141c598a0
  (`mov [rsp+0x10],edx; mov [rsp+8],rcx; mov eax,1; ret`) matches at /Od only with
  plain unused params `(void)Self; (void)Value;` — named local copies add a stack frame.

Slice-9 (all 15 bytes, C:\dds-root\dds-decomp\subagents\handoff\slice-9\results.csv): unsigned-index
float array setters/getters at +0xd0/+0xc8/+0xc0 byte-MATCH at cl141 /O2 only in plain
`Self->Field[Index] = Value` / `return Self->Field[Index]` float form (orig
488b81d00000008bd2f30f111490c3 etc.); `_mm_store_ss(&_mm_set_ss)` spills via stack
(27B, first_diff 0x7) and signed int index emits movsxd (first_diff 0x7). Home-store
getters 0x141bc6550/0x141bfa9d0/0x141bfa9e0/0x141c06ea0 MATCH at cl141 /Od only
(48894c2408488b442408...); /O2 drops the store (5B). Forward 0x141b1e000 relocation-only
jmp (first_diff 0xb, stop-at-callee 8/8); indexed ptr setter 0x141babe40 register-only
diff (mov r9d vs mov ecx, first_diff 0x4, full-run BUF 8/8); tzset wrapper 0x141bcbfd0
(Od call frame vs import call, IAT slot 0x141ea3860, 8/8 vs ret stub).
Slice-15 (all 17 bytes, /Od home-store `mov [rsp+8],rcx; mov rax,[rsp+8]; <op>; ret`): int32 getters
0x141c7c910 (+0x264), 0x141c7ca10 (+0x28c), 0x141c7cad0 (+0x280), 0x141c7caf0 (+0x250),
0x141c8c520 (+0x100), 0x141c8c570 (+0x124), 0x141c8c590 (+0x120), 0x141c8c5b0 (+0x11c),
0x141c8c5d0 (+0x118), 0x141ca38d0 (+0xa8) — MATCH at cl141 /Od only; /O2 drops home store (7B).
ReturnFalseHome 0x141c9c340 (`mov [rsp+0x18],r8d; mov [rsp+0x10],edx; mov [rsp+8],rcx; xor eax,eax; ret`,
17B) matches at /Od with `(Self, int32, int32)` plain unused params returning unsigned char 0.
GetSubobjectB0 0x141ca3480 (`add rax,0xb0` at /Od, 17B) matches via `&Self->FieldB0` cast form.

Slice-16 (all 17 bytes, C:\dds-root\dds-decomp\subagents\handoff\slice-16\results.csv): /Od home-store
int getters chain-deref 0x141caf610 (`48894c2408488b442408488b40208b00c3`, `*Self->Field20`),
0x141cc6bb0/0x141cf8f20/0x141cf8f50/0x141d1b850/0x141d4d180/0x141d52700, subobject
0x141d401a0 (`48 05 48 01 00 00` imm32 add at /Od for +0x148), high-word 0x141d519c0.
Split-or: 0x141d4d4a0 orig `or eax,0xc0; or eax,2` (17B) matches /Od only as
`(Value | 0xc0) | 2` with // Q14; plain `| 0xc2` folds to one `or eax,0xc2` (14B, first_diff 0x9).

Slice-18 (all 18 bytes, /Od home-store `mov [rsp+8],rcx; mov rax,[rsp+8]; <op>; ret`):
byte getters 0x141c7c8f0 (+0x26d), 0x141c7d220 (+0x254), 0x141c7d240 (+0x26e),
0x141c7d3a0 (+0x15c), 0x141c7d410 (+0x26c), 0x141c8c940 (+0x104),
0x141c8dca0 (+0xe8), 0x141cad640 (+0x318) and qword getters
0x141c7c050 (+0x258), 0x141c8cbd0 (+0xf0), 0x141c916d0 (+0x148),
0x141cabc60 (+0x188) — MATCH at cl141 /Od only; /O2 drops home store (8B).

Slice-17 (all 18 bytes, C:\dds-root\dds-decomp\subagents\handoff\slice-17\results.csv): /Od home-store
getters `mov [rsp+8],rcx; mov rax,[rsp+8]; <op>; ret` — qword getters 0x141c02b80 (+0x150),
0x141c57b90 (+0xa0), 0x141c724e0 (+0x720), 0x141c72730 (+0xe0), 0x141c7c030 (+0x2d8);
byte getters 0x141c460c0 (+0x175), 0x141c72950 (+0x148), 0x141c72970 (+0x15d), 0x141c78820 (+0x260);
bit0 getters 0x141bca670 (+0x27, `movzx eax,byte[rax+0x27]; and eax,1`), 0x141c4f120 (+0x50)
— plain `return Self->Field & 1` at /Od. ReturnTrueHome 0x141c59fe0
(`mov [rsp+0x18],r8; mov [rsp+0x10],rdx; mov [rsp+8],rcx; mov al,1`) matches /Od with three
plain unused qword params. All 12 MATCH at cl141 /Od; /O2 drops the home store (3-8B).

Slice-19 (all 18 bytes, cl141 /Od home-store, /O2 drops store to 8B): SetInt78ToZero 0x141cb0490, qword getters +0x80/+0x350/+0xb0 (0x141cd1760/0x141cdcce0/0x141d21410), byte getters +0x81/+0x80/+0xa8/+0xa9/+0x168, SetByte169ToOne 0x141d20c50, double return-second-arg 0x141d57610 (movsd xmm1 home+reload, rcx homed unused). Bits 0x141d232e0 (`mov [rsp+8],rcx; mov eax,[rsp+8]; sar eax,8; and eax,0xfffff`) matches only as `long long` param cast to int32 (Q14) — int32 param emits dword home 17B. Q5 private view structs only.
