# Model roster policy (learned from the 2026-12-16 review)

Hard rule enforced by tooling: **a solver session that makes no workspace file
writes for 15 minutes is STUCK and gets stopped** by the checkup automation
(`scripts\20-solver-check.py`, which now measures file activity, not just token
activity - a model can burn tokens forever while writing nothing).

## Task sizing per model

| Model class | Functions per session | Size guidance |
|---|---|---|
| Small/weak (cheapllm Qwen, LM Studio local models) | 1-3 | prefer <= 32-byte functions, full self-contained prompt |
| Inkling-2-mini (NVIDIA) | exactly 1 | may take a function up to 100 bytes |
| Muse / SubQ | up to 12 | small functions (<= 64 B) with a pre-made decompile log |

Never give a small model a 12-function slice with long decompile logs - that is
what stalled the Qwen sessions (74 min, 600k+ tokens, zero results).

## Provider notes

- NVIDIA-hosted models are slow to start: `kimi-k3.1-pro` hit the router queue
  timeout (15 s max wait), `minimax-m3.1-flash` idled with no workspace writes.
  `inkling-2-mini` was the only healthy NVIDIA session observed.
- Free opencode models hit usage limits mid-run; replace them, don't wait.
- A model that reports "running" is not necessarily working - check file activity.

## Evidence rules that keep coming up

- Notes on semantic rows MUST start with `SEMANTIC:` and put `tools=` last, or
  the merge gate skips the row (`scripts\16-prefix-semantic.py` can reorder).
- Rows marked `verified` for a disclosed non-relocation codegen difference
  (tail-collapse, store hoist) are allowed by the semantic protocol but should be
  flagged for verifier review - they are the rows a strict verifier downgrades.
- A session that ends "succeeded" can still have written no results: always check
  `results.csv` rows vs `addrs.txt` count before treating a slice as done.
