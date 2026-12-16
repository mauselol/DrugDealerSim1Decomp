# Roster-N171 notes (12 functions, all 27 bytes)

Slice: 0x141591380, 0x1415b51d0, 0x141623730, 0x1416aa220, 0x1416b8b50,
0x141706c40, 0x141730840, 0x1417616c0, 0x1417616e0, 0x141767640,
0x1418e63f0, 0x14193f040. Result: 3 byte MATCH, 9 RELOCATED_MATCH +
in-image differential 8/8 each (all cl141 /O2 /GS-).

## Reusable findings

- **28-byte aggregate copy (0x141623730)**: `*Out = Self->Blob; return Out;`
  only reproduces the original schedule with `__restrict` on BOTH pointers.
  Without it cl141 interleaves load/store per 16/8/4 chunk; with it the
  scheduler hoists all loads (4B tail first, then 16B movups, 8B movsd) and
  keeps all stores in address order. 12 copy-form variants probed (memcpy,
  scalar fields, FVector4+FVector, temporaries, const source, alignment 16)
  - only the restrict form matched. Evidence: orig == cand
  `8b4168 0f104150 f20f104960 0f1102 f20f114a10 894218 488bc2 c3`.

- **Enum membership predicate (0x1417616c0)**: a `||` chain over four values
  from one small set (or an equivalent `switch`) compiles to
  `cmp eax,6; ja out; mov ecx,0x6a; bt ecx,eax; jae out; mov al,1; ret;
  out: xor al,al; ret` - MSVC folds the set to its bitmask 0x6a and a `bt`.
  Writing the mask explicitly as `(0x6a >> Mode) & 1` after a `Mode > 6`
  guard does NOT reproduce it (cl emits sar/and with a branch, 24B).

- **Frame wrapper `A(Self); B(Self);` (5x: 0x141591380, 0x1416b8b50,
  0x141730840, 0x1418e63f0, 0x14193f040)**: exact 27B shape
  `push rbx; sub rsp,0x20; mov rbx,rcx; call A; mov rcx,rbx; add rsp,0x20;
  pop rbx; jmp B` - two REL32 fields only. The rbx save exists because Self
  is live across the first call; B is always a tail jmp.

- **Three int fields (0x141767640)**: three plain dword assignments compile
  to interleaved `mov eax,[rdx+k]; mov [rcx+off],eax` per element - a 12-byte
  aggregate would emit movsd + mov instead, so the interleaved form is the
  evidence for scalar fields.

- **Differential recipe (semdiff.py in the roster-N171 workspace)**: for
  RELOCATED_MATCH rows the patched bytes equal the original, so re-target the
  RAW candidate to a scratch VA: `field_scratch = field_patched + func_va -
  scratch` (0x144000000 works: every rel32 target stays in int32 range).
  Hook every branch32 target, record all 16 GPRs, skip the call/tail-jump by
  popping the return address and set rax to a per-case marker; compare stops,
  final rax/rsp_delta and buffer writes. Seed a qword pointer at a field
  offset per case when a null-guard would otherwise collapse the branch
  (0xa30 in 0x141706c40: case 0 null, rest non-null), and seed a global slot
  when the global is zero at rest (0x142fdd7b0 in 0x1417616e0 - otherwise the
  oracle is weak). Fault RIPs after a crash must be normalized by the
  code-placement delta before comparing error fields.

- **Stock oracle** (13-emulate-func.py) faults UC_ERR_READ_UNMAPPED inside
  the real callee for these wrappers (re-confirmed on 0x141591380,
  rip 0x14158dd2f) - the hooked in-image differential is the evidence.
