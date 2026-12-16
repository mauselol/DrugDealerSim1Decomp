# Practice tier — first functions

Purpose: calibrate the whole loop (evidence → decompile → UE C++ → lint →
differential test → tracker) on the SMALLEST verifiable functions before
stateful systems.

Selection (pending analysis): `ListSmallestFunctions.java` output, filtered:
- skip thunks/import stubs, compiler-generated glue, CRT/engine-library
  functions already identifiable from UE4.21 source
- prefer pure functions (math/getters/DataTable helpers) with no globals
  mutation, so a differential test is exact

Per function, this folder gets one `.cpp`:
- `// src: <provenance>` tag, real names, named fields at real offsets
- registered in `tracker/functions.csv` at `identified` first
- failure attempts logged via `tracker.py fail ...` (never dropped silently)

Template lives in `_template.cpp`. Do not mark anything `verified` without a
recorded semantic test (tracker enforces this).
