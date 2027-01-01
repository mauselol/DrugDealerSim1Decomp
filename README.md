# Drug Dealer Simulator decompilation

[![Progress](https://bytematch.dev/mauselol/DrugDealerSim1Decomp.svg)](https://bytematch.dev/mauselol/DrugDealerSim1Decomp)

We are turning the game's own C++ code back into readable source, one function at a time.
A function counts as solved only when our C++ compiles to **exactly** the same bytes as the game's.
A separate, smaller **equivalent** state records drafts whose only remaining differences are register choice,
stack slots, address form or harmless instruction order. `equiv` and `verify` also compare the game's unwind data
and refuse a different or unreadable record; a second agent confirms the real diff, source and declarations in
`attempts/<address>.equiv`. Without the game the unwind comparison is skipped and said so; a maintainer's review with
the game is still needed. Equivalent records have their own count and are never added to the matched number, badge or
percentage.
Run `python dds.py status` to see matched files and the equivalent count side by side.

The target is the game's own module: 635 functions of game logic (about 230 KB). Unreal Engine is not
part of it, and neither is the code Unreal generated for the game.

## Start

You need Windows, [Python](https://www.python.org/downloads/) 3.9 or newer, [Git](https://git-scm.com/),
and Drug Dealer Simulator (the first game) from Steam, build 21247724. No admin rights, no Visual Studio.

1. Fork [this repository](https://github.com/mauselol/DrugDealerSim1Decomp) on GitHub, then download your fork: `git clone <address of your fork>`
2. In that folder, run `python dds.py setup`. It finds your game, downloads Microsoft's compiler (about
   25 MB, which means accepting the
   [Build Tools licence](https://visualstudio.microsoft.com/license-terms/vs2022-ga-diagnosticbuildtools/))
   and checks that everything works. Your game files are only read.
   This needs Microsoft to keep offering compiler version 14.38 for download.

### With Antigravity or another AI agent

Open the folder in Antigravity and type `/solve`. It picks a function, solves it and checks it. To choose
one yourself, type `/solve 0x14047d620`. Other agents that read `AGENTS.md` work too: ask them to "solve a function".

### By hand

    python dds.py next              a few suggestions, small ones first
    python dds.py show ADDR         read the function
    python dds.py new ADDR          create the file to edit
    python dds.py check ADDR        compare it with the game
    python dds.py save ADDR         not finished? keep it for the next solver
    python dds.py class NAME        list the functions of a class
    python dds.py field OFFSET      find known fields at an offset

## Send it in

Make a branch, commit, push to your fork and open a pull request with the addresses in the title. Choose
`mauselol/DrugDealerSim1Decomp` as the destination; GitHub may suggest another project. An AI agent can do all
this for you: ask it to "submit it". On your first one, the automatic check waits until a maintainer allows it.
Small pull requests are best. `next` skips functions that are already in an open pull
request, but if it says it could not check them (or not all), look through the open ones yourself so you don't solve the
same function twice. For a big function, open an issue to say you are working on it.

GitHub checks the code bytes and compares MSVC symbols, including references to external functions and data.
Until a definition is submitted, all users of the address must agree. Symbols don't encode struct fields, so share
layouts between callers and providers and check their offsets. GitHub has no
copy of the game, so it can't check constants, strings or call targets. Before merging, a maintainer runs `python tools/review_pr.py NUMBER`, which checks everything, and reads the code.

The few functions already in `src/game` are there as examples, and the checker's own tests use them.

## What goes where

| Path | What |
|---|---|
| `functions.csv` | every function we are after: address, size, fingerprint, name |
| `src/game/<address>.cpp` | one solved function per file |
| `attempts/<address>.cpp` | unfinished but close, to start from; not counted |
| `attempts/<address>.md` | handover note, required for new or improved saved attempts; not counted |
| `attempts/<address>.equiv` | equivalent candidate/confirmed record; counted separately, never as matched |
| `src/include/types/` | the game's classes with real field names; you may name unknown parts |
| `src/include/methods/` | method declarations, added as people solve them |
| `dds.py` | the tool |
| `docs/AUDIT.md` | why the project was restarted |
| `docs/roadmap.md` | optional ideas for later: DLSS, co-op, ray tracing |

## For maintainers

`python tools/make_functions.py` rebuilds `functions.csv` from your game file; run it after changing that script or
when the project moves to another game version. `python tools/make_headers.py "path to DrugDealerSimulator.hpp"`
adds the class headers that are missing under `src/include/` from a UE4SS header dump; run it when a new dump has
new classes, and run `make_functions.py` again if it added any. Neither touches `core.h` or existing headers.

The leaderboard page is built from `main` with `python tools/make_leaderboard.py public`: it writes
`public/index.html` and the pictures in `public/img`. It needs only Python and git, so a web host can run it on each push.

## Rules

No game files, disassembly dumps or leaked source in the repository. You need your own copy of the game.
This is for learning and modding, and is not connected to the game's makers.
