# Codegen patterns

Look here when a diff will not close. Each line was tested with the project's compiler (MSVC 19.38, x64) and flags, on
small functions or the attempts named below. A large function can behave differently, so `check` decides.

| The game has | Write | Not |
|---|---|---|
| `maxss` then `minss` (clamp) | two steps: `float m = x < lo ? lo : x; return m < hi ? m : hi;` | one nested `?:` or early returns: `comiss` and a jump |
| `xor eax, eax`, then `mov qword ptr [..], rax`, not `mov qword ptr [..], 0` | two `int32` zero stores next to each other: `a = 0; b = 0;` | one 8-byte `= 0`: stores the constant directly |
| a store lands after the next field's load | free-and-clear written through a second helper | test and free directly in the one inline helper |
| a constant sits in the wrong register inside a hash mix | `a += b`, where `b` holds the constant | `a += 0x9e3779b9`: add the literal itself |
| `minss` alone | `a < b ? a : b` | `if (b < a) return b; return a;`: `comiss` and a jump |
| `cmov` | `?:`, or `if`/`else` that stores in both branches | |
| a jump around one store | `if (a > 0) *o = a;` | |
| `mov eax, 0`, `sub`, `cmovs` | `d < 0 ? 0 : d` | `d > 0 ? d : 0`: `xor`, `test`, `cmovg` |
| `delete`, then 0 stored once, skipped when null | `if (p) { delete p; p = nullptr; }` | `delete p; p = nullptr;`: 0 is stored on both paths |
| a list loop tested at the top, with a `jmp` back | `while (Skip(n))`, `Skip` a `static inline bool` helper | the condition written in the `while` |
| `call qword ptr [rbx]` after another call | call through the field | a local copy of the pointer: `call rbx` |
| `xmm6` saved, value loaded before a call | keep it in a local | read it after the call: the pointer is kept in `rbx` |
| `mov [rsp+8], ecx` before `sub rsp` | pass `&` of the parameter itself | `&` of a copy: stored after `sub rsp` |
| a smaller frame: two locals share a stack slot | put each in its own `{ }` block | |
| two struct locals in each other's stack slots | change whose address is used first | reordering the declarations: no effect |
| `lea` base and index the other way round | change which local gets its value first | |
| `call`, then `ret`, instead of a tail `jmp` | a local whose address is passed on, or one with a destructor, still lives | |
| a large result built straight through `rcx` | return one named local on every path | two different locals: copied with `movups` |

No effect in these tests, so do not spend tries on it: swapping the two sides of `+` or `*` (locals or fields), `const`
on a local, and `inline` on a small `static` function. `/Zc:inline` versus `/Zc:inline-` changed 0 of 634 target functions.

## Before trying a rewrite

- For two saved registers in the wrong slots, first check whether a parameter is used by address. The rule
  for two same-sized local structs does not predict where saved registers go.
- For a repeated mismatch, look at sibling attempts. `ReopenEntrance` and `ValidateActorIndex` share an empty
  string copy branch. Test a change on both before treating it as a general rule.
- Treat compiler-library suggestions as hypotheses. Check the version, flags, and shape of the example;
  keep the project flags fixed. Skip changes that would break the source rules.

## Measured on large attempts

- **Missing both bit scans (`SaveDataSnapshot`):** check for calls to the iterator builder. With `inline`,
  MSVC called `MakeBitIterator` twice (55/254 instructions matched). With `__forceinline` on that builder,
  both scans appeared (195/254). Forcing `SeekSetBit` as well changed no code.
- **Missing just the end scan:** the end iterator starts at `flags.NumBits`. Comparing `it.CurrentBitIndex`
  with `flags.NumBits` left one scan (156/254). Reading the count through `it.Array->NumBits` kept both.
  Replacing `it.CurrentBitIndex` with `start` in the two-scan version changed no code.
- **Registers differ long after cleanup (`NoticeDrugTook`):** check when the result of an output parameter
  is copied. Returning the constructed `FName` by value from a helper loaded it before `FMemoryFree`.
  An explicit copy before cleanup gave identical code. Using the output local directly loaded it after
  cleanup and swapped registers throughout the later field copies. Both builds were 2075 bytes.

## Reading hints

- `/fp:fast` turns a division by a constant into `mulss`: `x / 60.0f` and `x * (1.0f / 60.0f)` gave the same code.
  Write the one that says what is meant.
- `lea rax, [rax+rax*2]` and friends are also array strides: 12 and 36 bytes gave `lea`, 28 gave `imul`.
- `mov eax, 0x66666667` and `imul`: signed `/ 10`. `0xCCCCCCCD` and `mul`: unsigned `/ 10`. `cdq`, `and`, `add`,
  `sar`: signed division by a power of two; unsigned is only `shr`.
- `sub ecx, 1` / `je` chains are a `switch`: 3 to 5 cases gave a chain, 6 a jump table. An `if`/`else if` chain
  uses `cmp ecx, 1`, `cmp ecx, 2` with `jne`.
- Four byte stores of constants become one `mov dword ptr`.
- Stores of values already in registers keep the source order.
- `/GS` cookie: added for `char[5]`, `short[3]`, `int[3]`, `void*[4]` and structs of 12 or 16 bytes of numbers. Not
  for `char[4]`, `short[2]`, `int[2]`, an 8-byte struct, a `double`, or a 16-byte struct with a pointer in it.

The questions behind several of these come from the MIT-licensed
[open-decomp-library](https://github.com/chaosen3/open-decomp-library); the results here are our own.

## Filling or growing a TArray

- Read `Num` into a local first, guard on it and start the loop from it: `const int32 num = data.Num; if (num < needed)
  for (int32 i = num; i < needed; ++i) Add(data, 0.0f);`. Using `data.Num` directly in the loop gave 50 of 54 instructions
  in `0x140491220`; with the local it matches.

## TMap and TSet

Write them as Unreal does, inside `namespace { }`. Outside it, `check` allows unused copies
of inline constructors and destructors, but still refuses other extra public methods.

```cpp
struct FSetElementId
{
    int32 Index;
    __forceinline FSetElementId() {}                 // the constructors matter
    __forceinline FSetElementId(int32 i) : Index(i) {}
    __forceinline bool IsValidId() const { return Index != -1; }
};
// in the set: FindId(key) returns FSetElementId by value
if (Elements.Num - NumFreeIndices)
    for (FSetElementId id = Hash.GetAllocation()[h & (HashSize - 1)]; id.IsValidId(); id = Elements.Data[id.Index].HashNextId)
        if (Elements.Data[id.Index].Key == key) return id;
return FSetElementId(-1);
// Contains(key): FindId(key).IsValidId(). Find: element pointer or 0. map[key]: Find(key)->Value, no null test.
```

- The constructors alone turned `ATS_Manager::IsUpgradeBoughtInConn` from 52/78 instructions into `MATCH`.
- `Hash` is its own struct (`int32 Inline[2]; FSetElementId* Secondary;`) with a `GetAllocation()` member:
    `uint64 a = (uint64)Secondary; return (FSetElementId*)(a | (-(int64)!a & (uint64)Inline));`. A `?:` differs.
  - For a `uint8` blob cast to a map, repeat the cast for `Contains` and `[]`; one reference local differed.
  - `Empty`: `int32& first = FirstFreeIndex; int32& count = NumFreeIndices; first = -1; count = 0;` gave the
    game's store order.
- A map element is `{ struct { K Key; V Value; } Pair; FSetElementId HashNextId; int32 HashIndex; }`: with an
  `FString` in the pair, `HashNextId` is at 0x18, not 0x14.
- An `FString` copied out of a map and kept in registers: copy it, then move it into the key with a move
  constructor that assigns `Data`, `Num`, `Max` one by one (a whole `Text = other.Text` gives `movaps`).
- Copy constructor of that FString: fill a local `TArray<wchar_t> Copy` (`FStringResize`, then `wchar_t* d = Copy.Data;`
  `memcpy(d, src, n + n); Copy.Data = d;`) and assign its three fields to `Text`. `d` stays in a register across the call, as
  in the game (`ValidateActorIndex`, 90 to 184 of 194 instructions, with the lookup in a `__forceinline` helper). Declare
  `memcpy` itself (`extern "C"`); the block order for an empty string still differs.
