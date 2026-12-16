# Size-13 prologue fragments (Ghidra split at mov rax,rsp)

Evidence (roster-N18, 2026-12-15): 0x1400012c0, 0x1400027c0, 0x140002b80,
0x140003ac0, 0x140004a40, 0x140006080, 0x140006720, 0x140006a00, 0x140007fe0,
0x140008590, 0x140008670, 0x140008950 are all byte-identical 13 bytes:
`48897c240848897424104889e0` = `mov [rsp+8],rdi; mov [rsp+0x10],rsi; mov rax,rsp`.
No terminator; fallthrough continues into a separate Ghidra function at +0xd
(e.g. 0x14000867d size 54, 0x1400012cd size 4579 in all-functions.csv).
These are entry blocks of large real functions (CRT-style memory routines),
not standalone functions: a legitimate C++ function cannot end at byte 13.
Probes (alloca, alignas(64) locals, many live pointers, SEH __try, memcpy
wrapper) at cl141 /O2 /GS- do not emit this prologue. Unicorn oracle on the
full bodies faults (UC_ERR_READ/FETCH_UNMAPPED) for all 12. Record failed/
mismatch with continuation size + oracle error; do not claim SEMANTIC for
the fragment alone.
