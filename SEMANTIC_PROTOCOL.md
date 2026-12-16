# Semantic re-check protocol (Unicorn oracle) — for solver agents

Goal: verify functions whose `.obj` can never byte-match (rip-relative/global/tail-jump
relocations). The ORIGINAL image is executable truth; the candidate must reproduce it.

## Oracle
`python C:\drugdealersimdecomp\scripts\13-emulate-func.py "F:\dds-decomp\work\exe-copy\DrugDealerSimulator-Win64-Shipping.exe" <addr> <cases>`
maps the real PE at its image VAs, sets RCX=buffer(0x800 bytes), RDX=R8=R9=case*0x1111,
`buffer[i] = (i*131 + case*17) & 0xFF`, runs to a sentinel return, and prints per case:
`{"case":n,"rax":..,"writes":[[off,byte],..],"at_rax":"<64 bytes hex>"}`.

## Steps per function
1. Oracle: run with 8 cases, save output.
2. Write the candidate C++ (real names, `// src:` provenance, no Q1–Q14 violations).
3. Write a C++ harness `main` that, for the SAME cases, fills the buffer with the same
   formula, calls the candidate with the same args, and prints the same fields
   (`rax` masked to the function's real width: bool -> `&1`, int -> `&0xffffffff`,
   pointer -> print the pointee bytes at that address, not the pointer value).
4. Compile harness with vcvars64 + `cl /nologo /O2 /GS-`, run it, compare every case.
5. All cases equal (rax AND writes AND pointee content) => `SEMANTIC VERIFIED`.
   Any difference => failed with the first differing case and field.
6. Record in your results.csv: status=verified ONLY if semantic verified,
   byte_match=no, notes starting with `SEMANTIC: ...` describing oracle+cases+harness result.
   Otherwise status=failed with cause.

## Honest limits
- Pointer RETURN values differ across processes: compare pointee CONTENT only.
- If the callee/target of a thunk crashes under emulation, record failed(blocked)
  with the emulator error - do not hand-wave.
- Byte match stays a SEPARATE field; you are not allowed to mark byte_match=yes
  unless `ddscheck.py compare` printed MATCH (exact bytes).
