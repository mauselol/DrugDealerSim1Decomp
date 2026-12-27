# Why the project was restarted (27 December 2026)

The earlier version listed 4,529 functions as verified. That number did not hold up:

- **The source was missing.** 4,356 of the 4,529 had no source file in the repository, so nobody can re-check them.
- **Most were not game code.** 93 of them were in the part of the game file that holds the game's own logic. The rest
  were mostly Unreal Engine and libraries. The median size was 23 bytes.
- **2,948 were "semantic" matches**, meaning not shown to be byte-exact. The tool for this in the repository did not run,
  and once made to run it accepted wrong code: it never compared what a function writes to memory.
- **The compiler was wrong for game code.** The instructions said Visual Studio 2017. The game file was linked with the
  2022 toolset 14.38, and game functions match with it.
- **GitHub trusted the submitter.** The check compared two columns the submitter had typed in.

What was good: of the 173 functions that did have source, 172 really matched when compiled again. They are not game
logic for the most part, so they were left behind. Everything is still in the Git history before this change.

What is different now: only game code is listed, a function counts only while its source is here and compiles to the
same bytes, and call targets and constants are checked too.

The class and field names come from a UE4SS dump of the game. Compared with the game file's own tables, no class was
missing. Private fields have no names anywhere, so those are marked `unknown_`.

Known limits: 4 functions with jump tables are left out. The edges of the game's module were found from its own tables
and texts, so a few functions at either end may be missing. Some functions may need Unreal types we don't have yet.
