# DDS-CHECK standards — adopted from f4decomp (2026-12-14.2)

Adopted 2026-12-14 from https://f4decomp.com/standards.html / standards.json
(standards_version **2026-12-14.2**). DDS version: **DDS-2026-12-14.1**.
Rule changes bump DDS version; tracker rows record the version they were
decompiled under (`standards_version` column) and finish under it, as in F4.

F4's principle, kept verbatim in spirit: *"The bytes decide whether code is
right; the standards decide whether it is acceptable. A submission must pass
both."* DDS adaptation: for Blueprint-origin logic the bytes cannot decide,
so DDS adds the status ladder (identified → decompiled → reconstructed →
verified) — see bottom. REFUSE = not accepted even if it works. FLAG =
accepted, counted as debt until cleared. Every lint refusal names rule id,
file, line, offending text and fix (F4 visibility rule, adopted).

## Rule-by-rule adoption

### Q1 · No codegen steering — REFUSE (enforced in lint)
No `_ReadWriteBarrier`, `#pragma optimize/intrinsic/function`, `volatile` on
locals, `__declspec(noinline)` on invented helpers. DDS addition:
`__pragma(...)` refused (per f4decomp agents.md). Exception kept from F4:
volatile copied from a library's own declaration **cited with file:line**
(e.g. a UE4.21 engine header line) is not refused — it is Q14 debt.
DDS note: UE `check()`/`verify()` macros and `UE_LOG` are engine idiom, not
steering; they stay.

### Q2 · No assembly — REFUSE (enforced in lint)
No inline assembly (`__asm`, `_asm`), no hand-written `.asm` outside
`third_party/` or the exceptions list. Use intrinsics/plain C++.

### Q3 · No decompiler leftovers — REFUSE (enforced in lint)
No `undefined1/2/4/8`, `CONCAT*/SUB*/ZEXT*`, `param_N`, `uVar/iVar/pVar`,
`local_<hex>` (ordinary names like `local_face` are fine), `in_<REGISTER>`,
raw stack offsets. Adopted F4 extension: Geiger-1 shape (renamed decompiler
listing: `argument1`/`value1` names, raw-offset casts like
`*(uint32_t**)(argument1 + 0x60)`, placeholder casts) is **FLAG** debt
listed for rework (F4 has not yet decided refuse-vs-flag; we flag, matching
their current stance).

### Q4 · Fields by name — REFUSE on known types, FLAG on unknown (enforced in lint, split verdict)
No member access through pointer arithmetic on a type our shared headers
know: `*(T*)((char*)this + 0x48)` → REFUSE Q4. Where the header does not yet
know the field, raw-offset access is accepted but FLAGged until the field is
added to the shared header. DDS-specific: a `UPROPERTY` known from pak
reflection is a "known field" — offset-casting to it instead of naming it is
REFUSE. Fix = add the field to the shared header (header change), as F4.

### Q5 · Shared types only — REFUSE on shared, FLAG on pending (enforced via registry)
No private redefinition of a type the shared headers define. DDS shared
headers = our generated stub headers in `include/` (built from pak
reflection). Private type for a not-yet-shared class = FLAG debt, migrates
into `include/` when promoted (`checker/shared_types.txt` is the registry
the lint reads; types land there in waves, each wave re-linting the tree —
F4's header-wave process, adopted). Filler-array struct definitions
(`char pad[0x48]; int hp;`) are the canonical Q5/Q4 violation.

### Q6 · One name, one address, one definition — REFUSE (enforced via tracker)
Every function/global name binds to exactly one address and is defined in
exactly one unit. Tracker refuses duplicate bindings; lint refuses duplicate
definitions in one file. DDS analogue of F4's symbol registry = tracker CSV
(+ reflection names from the pak, which are ground truth when present).

### Q7 · Matched in its real file — REFUSE (enforced at tracker/compile gate, planned leg)
F4: a function counts only once it is byte-exact inside its real unit with
every already-matched neighbour. DDS adaptation: a function reaches
`verified` only when it (a) passes semantic tests isolated **and** (b)
still passes with the whole reconstructed module compiling/cooking and the
scenario re-run. Tracker enforces the paperwork half now: `tracker-set
status=verified` is refused unless `semantic_test` or `byte_match` is filled.

### Q8 · Real translation units — REFUSE (recorded in tracker; unit map TBD)
Units follow original source files, not address windows; one compiler flag
set per unit, a different set needs recorded proof. DDS reality: original
Byterunners source files are unknown; engine functions cite their UE4.21
path (real unit known), game functions get a unit by subsystem/class until
evidence (include order, COMDAT folding, reflection paths) proves better.
Tracker columns `unit` + `flags` record both; changing flags for a unit
requires a note citing the byte-match evidence (F4's checkpoint-proof rule).

### Q9 · Real names — FLAG (enforced in lint)
Names need an allowed source + provenance tag (`// src: ...`). F4 sources:
RTTI, exe strings, modding community, FO3/FNV twins, PDB builds. DDS
sources: **reflection metadata in the pak** (strongest; our PDB equivalent),
RTTI/strings in the shipping exe, UE4.21 engine source (for engine
functions), DDS2 twins (same-named function in DDS2's decompile — the
direct analogue of F4's FO3/FNV twins), public modding-community facts
(guides/Nexus), or a reasoned name. `FUN_<addr>` placeholders = FLAG debt.

### Q10 · Clean comments — REFUSE (enforced in lint, on comment text)
No model/tool/pipeline names, internal paths, e-mail addresses, or
pack/checkpoint ids in comments. Ordinary English is fine. DDS additions:
no Steam account ids, no local absolute paths, no AES-key material in
comments (keys never enter source, period).

### Q11 · Builds clean — REFUSE (planned; compile leg not built yet)
No compiler warnings at /W3, repo clang-format style; neither changes bytes.
Adopted as the compile-leg gate once the UE project exists (UE's own
warning level + our `.clang-format`). Noted honestly: F4 lists this as
planned on their side too.

### Q12 · Third-party code vendored — REFUSE (adopted as layout rule)
Library code with public source lives unmodified in `third_party/` with
checksums; game-side changes are reviewed diffs. DDS: this mostly means
*don't* paste UE4.21 engine code into game units — cite/include the engine;
UE's bundled zlib/PhysX/etc. stay engine-side. Tools (Ghidra etc.) are
never vendored into the reconstructed source tree.

### Q13 · Second-executable cross-check — FLAG (adopted; tracker column `second_build`)
Where another build of the same code exists, the same source should verify
there too — bonus when it holds, flagged when it doesn't. DDS has real
second executables: other DDS1 branches (default / Visual Update /
Controller Beta), the console ports' lineage, and DDS2 twins. Prefer the
plain form that verifies on both.

### Q14 · Semantics-neutral shaping is counted — FLAG (enforced in lint)
Redundant parens `((a))`, byte-driven statement order/temporaries/casts:
allowed, counted, declared with `// Q14:` at the spot. Volatile cited from
a library declaration (Q1 exception) counts here. Hand-written
compiler-generated functions (dynamic initialisers, deleting destructors)
count as debt. Lint flags `((...))` shaping and redundant casts; a `// Q14:`
declaration converts a would-be Q1/Q14 refusal into declared debt.

## F4 process rules also adopted
- **Verification = integration** (see Q7). **Fix the first difference first.**
- Field offsets come from evidence (disassembly/reflection), declared as
  named fields at real offsets — never filler arrays (Q4/Q5).
- Exceptions live in `checker/exceptions.json` (rule + pattern + reason),
  read by the lint; empty by default.
- Rule changes bump `standards_version`, are announced in this file's
  changelog, and in-flight rows keep their issued version.

## DDS status ladder (replaces F4's single MATCH for non-byte goals)
`unidentified → identified → decompiled → reconstructed → verified`.
- identified: name/class/signature from ≥1 provenance source, tracker row.
- decompiled: every basic block accounted for; offsets resolve to named fields.
- reconstructed: compiles in the UE project against shared headers.
- verified: differential semantic tests vs original oracle pass **and**
  Q7 integration holds. `byte_match` field records a genuine byte match
  when observed (pure native functions only; Bonus, not gate).
Practice rule adopted from F4: calibrate on tiny pure functions (DataTable
lookups, mixing helpers) before stateful AI/economy functions.

## Do-not-use list (binding — owner instruction 2026-12-14: "if there's something
you can't use or shouldn't be used, do not use it")

- **f4decomp's checker/service/symbols for DDS work.** `f4check`, its symbol
  map, packs, API/MCP submission flow are built for Fallout 4 1.10.163 +
  VC++ 2012 under that project's account terms. Verdicts on DDS would be
  meaningless. We use only their *public standards text* as a method template
  (this file) — no account, no connect flow, no submitting DDS code anywhere.
- **Leaked or confidential material.** No Byterunners/MovieGames source, PDB,
  dev build, or internal document from any leak source — adopted from F4's
  own rule ("never use material from leaked or confidential sources").
  Provenance tags may only cite: pak reflection, exe RTTI/strings, UE4.21
  public engine source, DDS2 decompile twins, public community facts.
- **Unvetted executables.** No trainers/cheat tables/mod tools from random
  mirrors, Discord re-uploads, or file hosts as evidence or to execute.
  Tools come only from pinned official releases in `tools/MANIFEST.json`
  (hash-verified) or official project pages. Community cheat tables
  (FearLess etc.) are *hints* for offsets at most — never authoritative,
  never run without a separate explicit go-ahead and vetting.
- **UnrealModUnlockerBasic against the pristine install** (it patches the
  shipping exe in place) — copies only, and only fetched from illusory.dev
  if that testing stage is ever approved. The DDS MODDING guide's Google
  Drive profile file is likewise fetched/used only at that stage, vetted.
- **System-wide installers on our own initiative.** Portable tools go to
  `C:\dds-root\dds-decomp\tools\` via the staged scripts; no admin installs, no PATH
  changes, no UE/VS installs without the owner's explicit go-ahead.
- **Wrong-era technology.** No UE5 APIs, no C++20-isms, no VS2022-only
  features in code targeting UE4.21; no DDS2 cooked `.pak`/`.uasset` droppped
  into DDS1 (technically incompatible and outside the educational scope);
  no key material, extracted assets, or game files in source/comments/repos.
- **Planned F4 checks claimed as enforced.** Where F4 marks a check planned
  (Q7 in-unit, Q11 /W3, Q12 layout, Q13 nightly), we record the same honest
  status here instead of pretending our lint covers it.

## Changelog
- DDS-2026-12-14.1: initial adoption of f4decomp standards 2026-12-14.2
  (Q1–Q14), with DDS mappings above. Enforced now: Q1–Q6, Q9, Q10, Q14
  lint + tracker gates. Planned: Q7/Q11 compile leg, Q8 unit map, Q12
  layout check, Q13 nightly cross-build (mirrors F4's own planned status).
