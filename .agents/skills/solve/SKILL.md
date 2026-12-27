---
name: solve
description: Solve functions of the Drug Dealer Simulator decompilation, meaning write C++ that compiles to exactly the game's bytes. Use when the user asks to solve, decompile or match a function, with or without an address.
---

# Solve a function

1. If `.local/config.json` is missing, run `python dds.py setup`.
2. No address given? Run `python dds.py next` and take one. Prefer a named one.
   `--min 30 --max 90` picks by size in bytes.
3. `python dds.py show ADDR --callers`. Also `show` the small functions it calls.
4. `python dds.py new ADDR` creates `src/game/<address>.cpp`.
5. Declare the method in `src/include/methods/<Class>.h`, with the right return and parameter types.
   If it calls a method of another class, declare that one in *that* class's file and include its type too.
6. Write the C++. Use the field names from `src/include/types/<Class>.h`; the comments there give the offsets.
   If the game reads inside an `unknown_` block, see *Unnamed fields* below.
7. `python dds.py check ADDR`. Lines marked GAME and YOURS are the differences. Change the C++ and repeat.
8. On `MATCH`, read the result once more: do the names and types make sense? Then run `python dds.py verify`.

## The file

```cpp
// address: 0x1404885f0
// name: ABU_UpgradeLineActor::RefreshDetails
// uses: ABU_UpgradeLineActor::ProcessForLevel = 0x1404848c0
#include "types/ABU_UpgradeLineActor.h"

void ABU_UpgradeLineActor::RefreshDetails()
{
    ProcessForLevel(CurrentLevel);
}
```

Every function or global you declare but don't define needs a `// uses:` line with its address in the game.
The checker compares it with where the game really points. Constants and strings need no line; they are compared directly.

Known names, from `functions.csv` or `show`, must be used exactly. If a function has no known name, give it one that says what it does. If you can't tell, use `Unknown_<address>`.

A small `static inline` helper in the same file is fine when the game's code was clearly built from one.
Globals are never defined in the file: declare them `extern` and add a `// uses:` line.
`TArray` has only `.Data`, `.Num` and `.Max`; write `list.Data[i]`.

## Unnamed fields

Private fields have no known name. Split the `unknown_` block in `src/include/types/<Class>.h` by hand. To name
an `int32` at 0x154 inside `uint8 unknown_150[0x10];`:

```cpp
    uint8 unknown_150[0x4];
    int32 starsLevel;                                           // 0x154
    uint8 unknown_158[0x8];
```

Add `static_assert(offsetof(TheClass, starsLevel) == 0x154, "layout");` at the bottom. Never change or remove a
field or `static_assert` that is already there.

## Reading the code (Windows x64)

- Arguments: `rcx, rdx, r8, r9`, then the stack from `[rsp+0x28]` at entry. In a method `rcx` is `this`.
- `float` arguments use `xmm0`-`xmm3` by position: the second argument is `rdx` or `xmm1`, never both.
- Results come back in `rax`, or `xmm0` for `float`.
- `movzx eax, byte ptr` returning is usually `bool` or `uint8`; `movsxd` is a signed `int32` used as an index.
- A `jmp` to another function at the end is a normal call in return position.
- `imul rax, rax, 0xa8` before an access means an array of 0xa8-byte structs.

## Getting from close to MATCH

- Swapped blocks, `je` where the game has `jne`: turn the `if` around or return early the other way.
- `jae` where the game has `jbe`: write the comparison the other way (`a >= b` or `b <= a`).
- Different registers or order: change the order of operands or statements, or add or remove a local variable.
- `if (!(a >= b))` and `if (a < b)` compile differently for floats. Try both.
- Your loop became vector code but the game's did not: loop with a pointer from `Data` to `Data + Num`.
- A field read twice in the game: use it twice instead of keeping it in a local. Read once: the opposite.
  If that is not enough, the second read may come from an inline helper.
- `mulss` by 0.0166667: the source multiplied by a constant such as `1.0f / 60.0f`; it did not divide.

A match does not prove an argument exists. A function that only passes a register on compiles the same with or
without that argument. Check the callee to see which registers it reads.
