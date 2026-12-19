# Roster-N116 notes (23-byte guard fragments, 2026-12-16)

Slice: 12 x 23-byte functions at 0x14104a520..0x141141730. Solver handled four of
them (session cap); all four are the same family: a one-store guard whose non-null
path is a `jne rel32` tail branch into a SHARED out-of-line block elsewhere in
`.text` (e.g. 0x14104d540 -> 0x140960f80, 0x14104b6c0 -> 0x14095f140,
0x141051fb0 -> 0x1409632b0, 0x14104d580 -> 0x140960f90). The function is exactly
the 23-byte fragment; the shared block belongs to no single caller.

## Recipe (byte-exact modulo the relocation)
Declare the shared block as an external function and call it in tail position:

```cpp
void SetSubObject220(FSubObject220* Sub, unsigned int Value);  // shared block

void SetField128(FOwner128* Self, unsigned int Value)
{
    Self->Field128 = static_cast<unsigned char>(Value);
    FSubObject220* Sub = Self->SubObject;
    if (Sub != nullptr)
        SetSubObject220(Sub, Value);
}
```

cl141 /O2 emits `mov byte [rcx+off],dl; mov rcx,[rcx+ptroff]; test rcx,rcx;
jne SetSubObject220; ret` - the `jne rel32; ret` layout (not `je; jmp`) comes out
automatically, as already recorded for N28/N54/N88.

## Verification
- `21-relocated-match.py` -> RELOCATED_MATCH on all four (23/23 bytes identical
  after patching the single REL32 field; raw first_diff 0x12).
- In-image differential (Unicorn): orig at its VA vs candidate at a scratch VA with
  the COFF REL32 patched to the original shared block; owner object in BUF, target
  pointer null / non-null, value byte varied, inner fields preset. Compare every
  GPR + buffer writes at the sentinel, or at the notify entry when the shared block
  branches there. 8/8 equal on each.
- Evidence: 0x14104d540 (dword store at sub+0x220), 0x141051fb0 (sub+0x224),
  0x14104b6c0 (flag byte +0x1b bit 2 and dirty byte +0x450), 0x14104d580
  (checked store at inner+0x220 + notify).

## Notes
- 0x141050f80 and 0x141050fa0 are near-twins (same shape, field 0x118 vs 0x119,
  different shared blocks) - solve separately.
- .pdata covers only the 3 thunks in this slice; the fragments are leaf-shaped and
  absent from the exception directory, so their extent comes from the disassembly
  (all end at the first `ret` after the `jne`).
