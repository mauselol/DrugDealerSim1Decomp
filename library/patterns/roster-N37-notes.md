# Roster-N37 notes (11 x 15-byte functions, 2026-12-17)

All 11 functions are 15 bytes; MSVC v141 cl 19.16.27054 /O2 /GS-.
Result: 6 byte MATCH + 5 SEMANTIC (RELOCATED_MATCH + in-image Unicorn 8/8).

## Byte MATCH (6)
- 0x14055d710 `Init12B`: `int`/`short`/`int` fields at +0/+4/+8 zeroed, return Self
  (`33 c0 89 01 66 89 41 04 89 41 08 48 8b c1 c3`; struct has a 2-byte gap at +6).
- 0x140566070 `AddOffsets`: `Field90 += rdx; Field98 += r8;` at +0x90/+0x98.
- 0x14080ad00 `ReleaseIndex`: `if (*Index != -1) { --Self->Field18; *Index = -1; }`
  (`dec [rcx+0x18]` from `Self->Field18 -= 1`).
- 0x140963630 `GetItem`: `return Self->Items[Index];` with `void** Items` at +0x200
  and signed int Index (`movsxd rdx,edx`).
- 0x140fba950 `GetEntry`: `return Self->Base + (long long)(Self->Count - 1) * 0x20;` -
  the cast to 64-bit before the multiply is required to get `cdqe` before `shl`.
- 0x141002290 `CallVtableSlot2B8`: real virtual call `Self->Slot2B8(0, Argument)` on a
  vtable skeleton; emits `mov rax,[rcx]; mov r8d,edx; xor edx,edx; jmp [rax+0x2b8]`.

## SEMANTIC relocation-only (5, cl141 /O2)
- 0x1405b6440 `TailVirtualFree`: `VirtualFree(Address, 0, 0x8000)` via dllimport emits
  `xor edx,edx; mov r8d,0x8000; jmp [rip+slot]`; slot 0x141ea2460 = KERNEL32!VirtualFree
  (PE import table). IAT slot patched to a stub in Unicorn: stop-at-target regs and
  full-run through a `mov rax,rcx; ret` stub equal 8/8. Stock oracle faults
  UC_ERR_FETCH_UNMAPPED rip=0x2b488b0 (slot content is the import trampoline).
- 0x1408b12f0 `ForwardField360ZeroFloat`: `Callee(Self->Field360, 0.0f)` emits
  `mov rcx,[rcx+0x360]; xorps xmm1,xmm1; jmp rel32`; stop-at-callee 8/8 with field and
  xmm1 seeded; stock oracle faults inside the real callee at 0x1408d5902.
- 0x140998430 `GetGlobalTableEntry`: `return GGlobalTable[Index];` emits
  `movsxd rax,ecx; lea rcx,[rip+table]; mov rax,[rcx+rax*8]; ret`; table 0x142eff020
  seeded per entry, indices -3..12, full-run 8/8. Stock oracle returns 0 (BSS zero).
- 0x140c32270 `IsGlobalModeThree`: `return GGlobalModeState->Field04 == 3;` emits
  `mov rax,[rip+slot]; cmp dword [rax+4],3; sete al; ret` (no eax clear); slot
  0x142f615b8 seeded to per-case buffer pointers, mode values cover ==3 and !=3; 8/8.
- 0x140e11c30 `ForwardGlobalArg`: `Callee(GGlobalForwardOwner, Argument)` emits
  `mov rdx,rcx; mov rcx,[rip+slot]; jmp rel32`; slot 0x142f9a308 seeded per case,
  stop-at-callee 8/8.

## Reusable notes
- In-image differential must seed the target global slot (or IAT slot) inside the
  mapped image for both original and relocated candidate runs; stock oracle alone is
  weak (BSS zero) or crashes when a null global is dereferenced.
- Fresh `Uc` per run and per-function scratch VAs (0x160000000 + idx*0x1000) avoid
  cached-TB issues; stop-at-callee compares rcx/rdx/r8/r9/rsp/xmm at the tail target.
- `21-relocated-match.py` validates all five relocation shapes (IAT rip, global rip,
  tail jmp rel32) on 15-byte functions without manual byte patching.
