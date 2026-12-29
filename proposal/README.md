# ReassignWorld with the game's own helper functions in the file

`UNextSingleton::ReassignWorld` (0x1404871b0, 2215 bytes, 582 instructions) is **not solved**. This package shows how
much closer it gets when the file may also define helper functions of the game that match on their own.

## How to run it

In the project folder, after `python dds.py setup`:

    python PATH/measure.py

`PATH` is this folder. The script changes nothing. It compiles each file with the project's own flags and compares every
function named in its `// name:` and `// body:` lines with the game, call targets included. `// body:` is new here: it
marks a function that the file defines instead of only declaring it. `dds.py check` does not know that line.

## Files

| File | Helpers it defines |
|---|---|
| `1404871b0_no_body.cpp` | none, as today's rules ask |
| `1404871b0_one_body.cpp` | 0x1402ff420 |
| `1404871b0.cpp` | 0x1402ff420, 0x14027ef60, 0x14045dd40, 0x140465a60 |
| `bodies/` | the first three of these, each alone. 0x140465a60 is already in `src/game` |

The source of ReassignWorld itself is the same in all three files.

## Results

| ReassignWorld with | Size | Bytes in place | Instructions | Without jump targets |
|---|---|---|---|---|
| no body | 2214 | 78 | 239 of 582 | 221 |
| 0x1402ff420 | 2224 | 1964 | 546 of 582 | 552 |
| all four | 2224 | 1964 | 546 of 582 | 552 |

Every body gives MATCH, both alone and inside the big files. "Without jump targets" ignores where a jump goes, so that
one missing instruction does not count many times.

So one body does all the work: once the compiler sees 0x1402ff420, it uses the registers the way the game does. The other
three change nothing here.

## What still differs

1. **The number of contexts.** The game keeps it in a register across the big loop and leaves out a test before the two
   last loops. Our compiler cannot know that the number stays the same, because the context list is handed to
   0x140246960, which is only declared: no body that matches is known for it.
2. **Operand order**, twice, in the read of the next actor.
3. **Two swapped registers** in one class test of the first search.

About point 1, measured apart from this package with an earlier form of `IsA`: with a body for 0x140246960 that is almost right (one compare is 32 bits
wide instead of 64), and `i < contexts.Num` instead of `i < count` in the two last loops, the size is exactly 2215 and
575 of 582 instructions match. That body is not included, because it does not match.

## Lines we are unsure about

- The two `__assume` lines in `IsA`. Unreal 4.21 has the same two statements at this place, in its own `IsA`
  (`UObjectBaseUtility.h`, the `ASSUME` macro), so they are part of the original program. The pull request for 0x140494d40
  has the same lines and explains them.
- `i < count` in the two last loops scores best with the bodies allowed here. The measurement above suggests that the
  original tests `contexts.Num` again. Both do the same.
- `helperActors.Data[helperActors.Num - j]` with `j` counting down looks odd, but a plain loop upwards scores much lower.
- `ActorAt` has two returns here and one `result` local in 0x140494d40. Both are ordinary code, and each scores best in
  its own file. In the game it is surely one and the same function.
- `FSearchState::FSearchState(world, type)` as a call is an MSVC extension. It builds the state in raw storage.
- The bodies are `static __declspec(noinline)` in the big files, so that they stay calls as in the game. A new rule would
  have to allow that.
- 0x140465a60 is copied from `src/game`, with its raw offsets.
- Names of types, helpers and fields are ours unless the project already had them. `IsVisible` and `IsBeingAdded` are
  guesses.

The code was written by an AI model (Claude). Variants of it were tried automatically and compared with the game.
`tools/permute.py` was not used.
