# Release Usage: packs-main.tar.gz

## Download
```bash
# From GitHub Release page:
wget https://github.com/rethiocantalt/DrugDealerSim1Decomp/releases/download/packs-main/packs-main.tar.gz

# Or via gh CLI:
gh release download packs-main -p packs-main.tar.gz -R rethiocantalt/DrugDealerSim1Decomp
```

## Verify SHA256
```bash
# Expected SHA256 (update per release)
sha256sum packs-main.tar.gz
# a1b2c3d4e5f6... (check release notes for current hash)
```

## Extract
```bash
# Extract directly into packs/ directory
tar -xzf packs-main.tar.gz -C packs/
# Result: packs/main/0xADDR/ directories created
```

## Expected Structure
```
packs/
└── main/
    ├── 0x140001000/
    │   ├── pack.json          # Metadata (address, size, flags, accept_also, signature, provenance)
    │   ├── starter.cpp        # Source template (edited in place)
    │   ├── original.bin       # Original function bytes from EXE
    │   ├── original.asm       # Real disassembly (Capstone)
    │   └── best_attempts.json # History of attempts
    ├── 0x140001010/
    │   └── ...
    └── ... (26k+ total)
```

## Pack.json Schema
```json
{
  "address": "0x14091f350",
  "size": 12,
  "flags": ["/O2", "/GS-"],
  "accept_also": [["/O2", "/GS-", "/Gs0"]],
  "signature": "void FUN_14091f350()",
  "provenance": "reasoned",
  "class_layout": {},
  "callees": {},
  "globals": {},
  "standards_checklist": ["Q1", "Q3", "Q5", "Q9", "Q14"],
  "kit_version": "2026-12-18.1"
}
```
Note: `class_layout`, `callees` and `globals` are currently always `{}` in
generated packs until the reflection data fills them.

## Usage After Extraction
```bash
# List available functions
python scripts/task.py --list --max-size 512 --json

# Solve a function
python scripts/solve.py 0x140001000 --auto --max-attempts 5

# Verify health
python scripts/doctor.py --ci
```

## For CI / Fresh VM
```bash
# One-command bootstrap (includes pack download if --ci used)
python scripts/bootstrap.py --ci
```