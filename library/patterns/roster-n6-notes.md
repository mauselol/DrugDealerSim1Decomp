# Roster-N6 notes (12 functions, all 12 bytes)

Result: 1 byte MATCH at cl141 /O2 /GS-, 11 SEMANTIC relocation-only
(RELOCATED_MATCH + in-image unicorn differential 8/8, fresh Uc per run,
candidate placed at 0x160000000 with REL32 fields re-targeted to the original
absolute targets, execution stopped at the tail target via a code hook).

## Byte MATCH
- 0x14143c800 `IsElementNonZero`: `mov eax,edx; cmp qword [rcx+rax*8+0x20],0;
  setne al; ret`. Index parameter is `unsigned int` - a signed `int` makes
  cl141 emit `movsxd rax,edx` (first_diff 0) instead of `mov eax,edx`.
  Owner modelled with named fields up to the `Elements` array at +0x20 (Q5 debt).

## Relocation-only forms (all RELOCATED_MATCH, 1 REL32 field each)
- 6x load+tail-jmp (`mov rcx,[rcx+0x328|0x338]; jmp rel32`):
  0x141442740->0x1412ba000, 0x1414428c0->0x1412ba630, 0x141442b20->0x1412bb500,
  0x141442b30->0x1412bb5a0, 0x141442b40->0x1412bb5f0, 0x141443260->0x1412ba070.
  Source `Target(*reinterpret_cast<void**>(reinterpret_cast<char*>(Owner)+off))`
  inlines to exactly the 7-byte load + 5-byte jmp. Differential: seeded inner
  markers (incl. null case 0) arrive in rcx at the target; all GPRs incl. rsp,
  xmm0, buffer and stack equal.
- 2x add+tail-jmp (`add rcx,0xd8|0x280; jmp rel32`):
  0x1415558b0->0x141591760, 0x14158dfc0->0x14156f980. A plain
  `reinterpret_cast<FInner*>(reinterpret_cast<char*>(Owner)+k)` argument
  produced the `add rcx,imm32` encoding (48 81 c1 ...), not `lea`.
- 3x global float getter (`mov rax,[rip+slot]; movss xmm0,[rax]; ret`):
  0x1415521a0 slot 0x142fceae8, 0x141553430 slot 0x142fceac0,
  0x141553450 slot 0x142fce898. Source `extern float* g; return *g;`.
  Differential: the slot is seeded to BUF+0x100 and xmm0 compared as float
  bits (1.5..12.0); stock oracle is a weak oracle here (slot unseeded).

## Pitfalls
- unicorn 2.1.4: `reg_read(UC_X86_REG_XMM0, c_uint64*2)` returns 0 and does not
  fill the array; the plain `reg_read(UC_X86_REG_XMM0)` return value is the
  low 64 bits.
- The shipped function size from Ghidra is 12 (0xc) for every entry; earlier
  rows claiming 13/20 swallowed bytes of the next function.
