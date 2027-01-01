---
name: solve
description: Solve and submit functions of the Drug Dealer Simulator decompilation, meaning write C++ that compiles to exactly the game's bytes. Use when the user asks to solve, decompile, match or submit a function, with or without an address.
---

# Solve a function

1. If `.local/config.json` is missing, run `python dds.py setup`. If there is no unfinished work, start from the
   latest version: `git switch main`, then `git pull https://github.com/mauselol/DrugDealerSim1Decomp.git main`.
2. No address given? Run `python dds.py next` and take one. Prefer a named one. `next` skips functions that are
   already in an open pull request, but if it says it could not check them (or not all), check
   https://github.com/mauselol/DrugDealerSim1Decomp/pulls yourself.
   `--min 30 --max 90` picks by size in bytes.
   If the work will go into a pull request, claim the addresses first (*Claim*).
3. `python dds.py show ADDR --callers`. Also `show` the small functions it calls (several addresses at once work).
   A name marked "our name" was chosen in an earlier solved file, not by the game: use it as it is.
4. `python dds.py new ADDR` creates `src/game/<address>.cpp`. If `show` or `next` mentioned a saved attempt, this
   starts from it.
5. Declare the method in `src/include/methods/<Class>.h`, indented by four spaces, with the right return and
   parameter types.
   If it calls a method of another class, declare that one in *that* class's file and include its type too.
6. Write the C++. Use the field names from `src/include/types/<Class>.h`; the comments there give the offsets.
   If the game reads inside an `unknown_` block, see *Unnamed fields* below.
7. `python dds.py check ADDR`. By default it prints hints: moved or unpaired calls, changed references or
   constants, stack slots, register swaps, jumps and source lines (`~line N`). They are estimates; the last line
   tells how many exact GAME/YOURS lines are hidden and `python dds.py check ADDR --full` shows them. Change one
   thing and repeat. A `WARNING` about declarations is advice only: check conflicts with solved code before
   conflicts with other drafts, and do not mass-edit headers. If every difference is only register choice, stack
   slots, address form or harmless order, it adds a place-only hint and compares the game's unwind data; a
   differing or unreadable unwind record is named there, and without the game that check is skipped openly. Clean
   source and declarations still have to be checked yourself.
8. On `MATCH`, read the result once more against *Code quality* and *What counts as a trick* in `AGENTS.md`, and look at
   `python dds.py quality ADDR`. Then run `python dds.py verify`, and delete its attempt, its `.md` note and any
   `attempts/<address>.equiv` record.

If you give up after your tries, run `python dds.py save ADDR`. It moves your file to `attempts/` for the next solver
if it is closer than what is there. Keep the header lines it needs and include them and the attempt in your pull request
(*Submit*). If it is not saved, delete your file and the lines you added for it.

Every new or improved saved attempt needs `attempts/<address>.md` updated in the same pull request. `save` creates the
note from a template with revision, score, size, difference summary, cause estimate, differing calls and declaration
conflicts already filled in. Fill in every TODO: what the function does (a line or two), what is certain and what is
guessed, the real cause, every idea tried as one line `idea -> what happened` (scores when measured), next ideas in
order of promise, and related functions. Keep it short: at most 40 lines, and a few honest lines are enough. Add
history and remove only what is proven wrong. No local paths, people's names or listings. `show` prints the note. Old
attempts without a note stay valid until touched.

A `MATCH` that needs a trick is not solved. Do not save or submit it as a match; restore the clean draft, save that
if useful, and say which line it is.

## Equivalent (not solved)

A clean saved draft that only differs in registers, stack slots, address form or harmless instruction order, and
fits the game's unwind data and solved declarations, may be recorded as equivalent, never as solved. `equiv` and
`verify` compare the game's unwind data and refuse a different or unreadable record. Read *Equivalent (not solved)* in
AGENTS.md for the rule, the record fields and who may confirm it. Keep its required handover note updated, save the
draft, run `python dds.py equiv ADDR` for the hashes and hint, write `attempts/<address>.equiv` with
`state: candidate` and stop there; a second agent confirms it.

## Claim (ask the user first)

A claim tells other solvers what you are working on, so you don't do the same work twice. It is a draft pull request
with no changes yet, and `next` skips the addresses in its title. Claiming publishes to GitHub, so ask the user once.

1. Check the commit e-mail as in *Submit*, step 2.
2. `git switch -c solve-14047d620`, `git commit --allow-empty -m "Claim 0x14047d620"`, `git push -u origin HEAD`.
3. `gh pr create --draft --repo mauselol/DrugDealerSim1Decomp --base main --title "Claim 0x14047d620" --body "Working on it."`
   Start the title with `Claim`, then up to 10 addresses. Without the GitHub command line, give the user the link that
   `git push` printed and ask them to open it as a draft.

A claim is closed **6 hours** after it was opened. Send what you have before then. To finish, commit your work to the
same branch, push, and use `gh pr edit --title "Solve 0x14047d620"` and `gh pr ready`. Close a claim you give up on.

## Submit (only when the user asks)

If you claimed the functions, use that branch and pull request: do steps 1, 2 and 4, push, and finish as under *Claim*.

1. `python dds.py verify` must show 0 problems.
2. `git config user.email` must end in `@users.noreply.github.com`, because commits are public. If not, ask the user for
   their address of that kind (GitHub, Settings, Emails) and set it for this folder only.
3. Make a branch named after the address: `git switch -c solve-14047d620`.
4. Add only the new `src/game` files, your `attempts` files (including `.md` notes and deleted ones) and the
   changed files in `src/include`. Read `git diff --cached` before committing.
5. Push the branch to the user's own copy: `git push -u origin HEAD`.
6. Open a pull request into `main` of `mauselol/DrugDealerSim1Decomp`, with the addresses in the title. With the GitHub
   command line: `gh pr create --repo mauselol/DrugDealerSim1Decomp --base main`. Without it, give the user the link
   that `git push` printed, and tell them to check the destination.
7. Don't merge it yourself.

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
The checker compares it with where the game really points. Constants and strings need no line; write their values in the
code, and they are compared directly. GitHub's check has no game, so it compares no constants, strings or call targets.

Known names, from `functions.csv` or `show`, must be used exactly. If a function has no known name, give it one that says what it does. If you can't tell, use `Unknown_<address>`.

A small `static inline` helper in the same file is fine when the game's code was clearly built from one. It must really be
inlined.
Globals are never defined in the file: declare them `extern` and add a `// uses:` line.
`TArray` has `.Data`, `.Num`, `.Max` and works in `for (const T& x : list)`; there is no `[]`, write `list.Data[i]`.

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

Before you write a bare offset such as `obj + 0x654`, run `python dds.py field 0x654`: a class may have a named field
there. Use a bare offset only if no class fits, and say why in a comment.

## Reading the code (Windows x64)

- `js +031` goes to the line `+031`. A jump back up is the end of a loop, and the loop starts at that line: a test before it
  and the same test at its end is a plain `while`.
- Arguments: `rcx, rdx, r8, r9`, then the stack from `[rsp+0x28]` at entry. In a method `rcx` is `this`.
- `float` arguments use `xmm0`-`xmm3` by position: the second argument is `rdx` or `xmm1`, never both.
- Results come back in `rax`, or `xmm0` for `float`.
- `movzx eax, byte ptr` returning is usually `bool` or `uint8`; `movsxd` is a signed `int32` used as an index.
- A `jmp` to another function at the end is a normal call in return position.
- `imul rax, rax, 0xa8` before an access means an array of 0xa8-byte structs.

## Getting from close to MATCH

Start with one question: does the draft do the same work?

1. Compare calls, constants, fields and branch conditions in the corresponding blocks. The hints name shifted or
   unpaired calls, changed references and constants, stack slots, register swaps and source lines; they are
   estimates. On `DIFFERENT`, a call at another position can appear unnamed or be paired with a different call.
   Check `show`, the declarations and the surrounding code before editing `// uses:`. Resolve every target error
   before claiming a match.
2. A changed jump distance or a different register save at entry can follow from a later edit. Find the first
   different operation in the body. For missing code, check helper calls, real types, copies and cleanup first.
3. If the operations line up, follow the first changed value from its definition to its last use. For a stack
   difference, check address-taking, lifetime and parameters. For moved code, compare the intervening reads
   and writes. See [codegen.md](codegen.md) for tested examples and edits that did nothing.
4. If one small rewrite looks useful, try it and record the result. Optional short search:
   `python tools/permute.py ADDR --time 30 --jobs 2 --fresh`. Review each change for meaning. Stop after repeated
   identical results; keep the best clean draft and update the required handover note `attempts/<address>.md` as in
   `AGENTS.md`.

More tested patterns, such as clamps, loops and stack layout: [codegen.md](codegen.md).

Compare matching instructions first, then bytes in the right place, as `save` does. In `NoticeDrugTook`,
copying the name before cleanup raised the instruction count from 322 to 348 while matching bytes fell from 492 to 485.

- Swapped blocks, `je` where the game has `jne`: turn the `if` around or return early the other way.
- `jae` where the game has `jbe`: swap the sides of the comparison (`a >= b` becomes `b <= a`) or test the opposite.
- For swapped registers, check which value is initialized first and which one lives across a call. Avoid dummy locals.
- Floats are compiled with `/fp:fast`, like the game. `a < b`, `b > a` and `!(a >= b)` can compile differently: try all
  three. A sum in the wrong order: build it up in a local with `+=`, one line per part.
- Your loop became vector code but the game's did not: use `for (const T& x : list)`, not an index. If the game also
  tests `Num` before reading it again (`cmp [..], 1` / `jl`, then `movsxd`), put `if (list.Num < 1) return ...;`
  before the loop.
- A field read twice in the game: use it twice instead of keeping it in a local. Read once: the opposite.
  If that is not enough, the second read may come from an inline helper.
- `mulss` by 0.0166667: `x / 60.0f` or `x * (1.0f / 60.0f)`; with `/fp:fast` both compile the same.
- `__security_cookie` and `__security_check_cookie`: the function has an array or a plain struct on the stack. The
  compiler adds them itself; don't write or declare them. If yours has them and the game's doesn't, a local class may
  hold an `unknown_` array that is only padding: remove the array if the layout checks still pass.
- TMap lookup: define `struct FSetElementId { int32 Index; };` and pass it by pointer (see src/game/140475710.cpp).
- Round float down to int32: `_mm_cvtss_si32(_mm_set_ss(v + v - 0.5f)) >> 1` (see src/game/140487a60.cpp).
- `lea` of 0x140000000 and a `jmp` to a register: a `switch`. `show` lists where each case goes as `(table)` lines.

A match does not prove an argument exists. A function that only passes a register on compiles the same with or
without that argument. Check the callee to see which registers it reads.
