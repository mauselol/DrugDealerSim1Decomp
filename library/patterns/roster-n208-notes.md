# Roster-N208 notes (12 functions, all 29 bytes)

Result: 8 byte MATCH at cl141 + 4 SEMANTIC verified (byte_match=no), the 4 being
RELOCATED_MATCH (`21-relocated-match.py`) plus stop-at-callee Unicorn differentials 8/8.

## /Od home-store group (11x, 29B)
Functions carrying `mov [rsp+8],rcx` / `mov [rsp+0x10],rdx` prologues match at
cl141 **/Od** (not /O2, which drops the home stores, first_diff 0x0). Examples:
0x141bc71f0 `Field68 = Field60`, 0x141c55ba0 `return IntData50 + Index` (64-bit
index), 0x141c58930 `*Slot = Value; return Slot;`, 0x141c594c0, 0x141c61410,
0x141cada20. One function (0x141bbe2e0) is optimized and matches at /O2 instead -
opt level varies per original translation unit, so always try both.

## Reading the home stores as a signature oracle
- An unused second parameter still gets homed: `mov [rsp+0x10],rdx` proves the
  source declared 2 args even when Ghidra shows one (0x141bc71f0).
- Store width = parameter width: `mov [rsp+0x10],rdx` qword -> 64-bit param
  (0x141c55ba0 needs `long long index`; an `int` index is 1 byte shorter and
  stores edx), `mov [rsp+8],ecx` dword -> int, `mov [rsp+0x10],dx` word ->
  short (movzx at use -> unsigned short).

## Branch layout
0x141bbe2e0 matches only the `if (Index >= Count) return nullptr; return
Begin[Index];` spelling (bad block first, `jb` to good path). The `if (Index <
Count)` spelling emits the opposite layout (30B, `jae`).

## Relocation-only wrappers (4x)
0x141beb5a0 (call), 0x141c0e330/350/370 (lea global 0x1428e79f0 + call). Stock
oracle crashes (UC_ERR_FETCH_UNMAPPED in callee); recipe used: fresh Uc per run,
candidate .text at scratch 0x160000000 with COFF REL32 fields patched to the
original absolute targets (`disp = target - (scratch + field_off + 4)`), emu
until callee entry, compare all integer regs + xmm0 + rsp_delta. 8/8 each.
Note REL32 patch base is the byte after the field, not the instruction start.

## Q14 shaping
0x141c61410 `*((unsigned short*)((char*)Self->ShortData - 2)) = Value;` matches
byte-exactly; the natural `Self->ShortData[-1] = Value;` is 38B (extra index
sign-extension). Declared with a `// Q14:` comment.
