# SEMANTIC_PROTOCOL.md — Oracle Differential Protocol

When a function cannot byte-match due to relocations (calls, jumps, global refs), it can still be **verified** by proving semantic equivalence via oracle differential.

---

## When to Use

A function needs semantic proof when:
- `check.py` returns `EQUIVALENT` (heuristic) or `DIFFERS` with relocation-related reasons
- The function contains calls, tail jumps, IAT calls, or global references
- Raw `.obj` bytes differ from original due to COFF relocations (zeros in unlinked object)

**Byte-exact is always preferred.** Use semantic proof only when byte-match is impossible.

---

## Two Verification Layers

### Layer 1: Relocated Match (`21-relocated-match.py`)

Patches COFF relocations in the candidate `.obj` to the **true target VAs** from the original EXE, then compares all bytes.

```bash
python scripts/21-relocated-match.py \
  <exe> <addr> <size> <candidate.obj> \
  [--symbol NAME] [--func-offset N] \
  [--force-direct-patch] [--json out.json]
```

**Verdicts:**
- `RELOCATED_MATCH` — All bytes match after patching → **VERIFIED**
- `RELOCATED_MISMATCH` — Bytes still differ → Not equivalent
- `UNCHECKABLE` — Relocations couldn't be applied → Inconclusive

**How it works:**
1. Disassembles original EXE function at its VA → gets true relocation targets
2. Parses candidate `.obj` COFF → finds `.text*` sections + relocations
3. Aligns candidate instructions to original (by index or SequenceMatcher)
4. For each REL32-family relocation in candidate window:
   - Computes patched displacement: `target_va - (func_va + cand_insn_off + cand_insn_len)`
   - Patches candidate bytes in place
5. Compares patched candidate bytes to original bytes

**Limitations:** Only handles REL32-family relocations (0x0004–0x0009). Other relocation types (ADDR64, SECREL, etc.) cause `UNCHECKABLE`.

---

### Layer 2: In-Image Differential (Unicorn Emulator)

Runs both original and candidate code in the **same Unicorn emulator instance**, comparing observable behavior across 8 deterministic test cases.

```bash
# Via prove.py (recommended)
python scripts/prove.py 0xADDR --pack dir --record --json

# Or directly via emulate_func.py
python scripts/emulate_func.py <exe> <addr> 8 [--seed-args]
```

**Test Cases (8 per function):**
| Case | RCX (buffer) | RDX/R8/R9 | Buffer Content |
|------|--------------|-----------|----------------|
| 0 | 0x200000000 | 0x1111 | `(i*131 + 0*17) & 0xFF` |
| 1 | 0x200000000 | 0x2222 | `(i*131 + 1*17) & 0xFF` |
| ... | ... | ... | ... |
| 7 | 0x200000000 | 0x8888 | `(i*131 + 7*17) & 0xFF` |

**Compared Observables (per case):**
- `RAX` return value
- `XMM0` return value (float/double)
- Memory writes to buffer (up to 64 bytes)
- Content at `RAX` if `RAX` points to mapped memory
- Crash/UC error (must match)

**Verdicts:**
- `EQUIVALENT` — All 8 cases match on all observables → **VERIFIED**
- `DIFFERS: case_N_rax_mismatch` / `xmm0_mismatch` / `memory_write_mismatch` / `crash_diff` — Not equivalent
- `UNKNOWN` — Emulator error (e.g., callee crash) → Inconclusive

**How it works:**
1. Maps real PE sections at their VAs in Unicorn (original image)
2. For original: runs function at its VA in original image
3. For candidate: patches function bytes at same VA with candidate code, then runs
4. Uses trampoline (`STUB`) to capture `XMM0` on return
5. Sentinel return address (`0xDEADBEEF`) stops emulation

---

## Combined Workflow (`prove.py`)

```bash
python scripts/prove.py 0xADDR --pack packs/main/0xADDR --record --json
```

**Steps:**
1. Runs `check.py` → gets candidate bytes (compiles starter.cpp)
2. Loads original bytes from `pack/original.bin`
3. Runs **Layer 1**: `21-relocated-match.py` on candidate `.obj`
4. Runs **Layer 2**: In-image differential (8 Unicorn cases)
5. **Verdict:**
   - If Layer 1 = `RELOCATED_MATCH` → **VERIFIED** (strongest)
   - Else if Layer 2 = `EQUIVALENT` → **VERIFIED** (behavioral)
   - Else → `REFUTED` or `UNKNOWN`
6. If `--record` and VERIFIED:
   - Writes `equivalent/0xADDR.json` (proof artifact)
   - Appends `equivalent.txt` line: `0xADDR size semantic <reason>`

---

## Recording Semantic Verification

When verified, the result row in `results.csv` / tracker:

```csv
addr,size,name,class,status,byte_match,semantic_test,solver,model,notes
0x140002000,47,ProcessEvent,game,verified,no,"Relocated match: 3 relocations patched, all bytes match",Nuhhder,model,
0x140003000,62,GetWorld,game,verified,no,"Semantic equivalent: 8/8 cases match (rax, xmm0, mem)",Nuhhder,model,
```

**Required fields for semantic:**
- `status=verified`
- `byte_match=no`
- `semantic_test` = description of proof (must start with "Relocated match:" or "Semantic equivalent:")
- `notes` must end with `tools=...` listing tools used

---

## Limitations & Caveats

| Limitation | Impact |
|------------|--------|
| Only 8 test cases | May miss edge cases; not a formal proof |
| Callee crashes | If function calls external that crashes in emulator → `UNKNOWN` |
| Self-modifying code | Not handled (rare in DDS1) |
| Timing-dependent code | Not detected |
| Floating-point non-determinism | NaN payloads may differ; `xmm0` compared as raw bits |
| Stack/heap allocation | Emulator uses fixed buffers; `malloc` not emulated |

**Mitigations:**
- Use `--seed-args` for pointer-heavy functions (maps args to valid buffer)
- Hook/stub known-crashing callees in `emulate_func.py`
- For blocked oracles: use in-image differential with callee stubs

---

## Recording Failed Proofs

If proof fails, record in `results.csv`:

```csv
0x140004000,55,ComplexFunc,game,failed,no,"Semantic proof failed: DIFFERS case_3_rax_mismatch",Nuhhder,model,tools=prove.py
```

And update `best_attempts.json` so next agent starts from closest attempt.

---

## Tools Reference

| Tool | Purpose | Key Options |
|------|---------|-------------|
| `21-relocated-match.py` | COFF relocation patching + byte compare | `--symbol`, `--func-offset`, `--force-direct-patch`, `--json` |
| `13-emulate-func.py` | Unicorn emulation of original EXE | `--seed-args`, `--bufsize` |
| `emulate_func.py` | Reusable emulator (original + candidate) | `run_emulator_on_candidate()`, `compare_emulator_results()` |
| `prove.py` | Combined workflow | `--record`, `--json` |
| `check.py --quick-check` | Heuristic + emulator quick-check | `--quick-check` |

---

## Best Practices

1. **Always try byte-match first** — only use semantic when relocation prevents it
2. **Run both layers** — relocated-match is stronger proof; differential catches logic errors
3. **Record everything** — `equivalent.txt` + JSON artifacts are auditable
4. **Use `--seed-args`** for functions with pointer parameters
5. **Report blockers** — if oracle fails, file issue with `function-flag` template