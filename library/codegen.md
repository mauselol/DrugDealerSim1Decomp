# DDS1 Codegen Reference: Diff Pattern → Source Lever

**Version:** DDS-2026-12-18.1  
**Compiler:** MSVC 19.16.27054 (VS2017 v141) /O2 /GS-  
**Architecture:** x64 (AMD64)

---

## How to Use

When `check.py` reports a diff, look up the **Diff Pattern** below to find the **Source Lever** to try.  
Each entry shows: the symptom in the instruction diff, the C++ source change to attempt, and the compiler flag (if any).

> **Rule Q8:** Changing flags requires byte-match evidence in the PR notes.

---

## Register Allocation (regalloc)

| Diff Pattern | Source Lever | Notes |
|---|---|---|
| Values in different registers (e.g., `rax` vs `rcx`), same instructions | Reorder local variable declarations | Declaration order affects register allocation. Try declaring in reverse order. |
| Scratch register choice differs (e.g., `r8` vs `r9`) | Add/remove `__restrict` on pointer parameters | Helps compiler pick consistent registers. |
| Same logic, different register assignment | Add dummy local variable | Changes stack layout → register pressure. |

**Example:**
```cpp
// Before: uses rcx
int a = foo(); int b = bar(); return a + b;

// After: uses rax (declaration order swapped)
int b = bar(); int a = foo(); return a + b;
```

---

## Instruction Scheduling (schedule)

| Diff Pattern | Source Lever | Notes |
|---|---|---|
| Same instructions, different order | Reorder independent statements | Compiler may schedule differently based on statement order. |
| Load/store reordered | Use temporary variable | `int t = *p; *q = t;` vs `*q = *p;` |
| Loop instructions reordered | Rewrite loop as `while` vs `for` | Changes induction variable handling. |

**Example:**
```cpp
// Before
for (int i = 0; i < n; ++i) { a[i] = b[i]; }

// After (sometimes fixes schedule)
int i = 0;
while (i < n) { a[i] = b[i]; ++i; }
```

---

## Stack Frame / Frame Size (frame)

| Diff Pattern | Source Lever | Notes |
|---|---|---|
| Stack size off by 8/16 bytes | Add/remove local variable | Each local typically adds 8 bytes (x64). |
| `__chkstk` probe present/absent | Use `/Gs0` flag | Forces stack probe for frames > 4KB. |
| Shadow space handling differs | Explicitly declare all register params | Forces home space allocation. |

**Example:**
```cpp
// Before (no shadow space for 4 args)
void foo(int a, int b, int c, int d) { ... }

// After (forces home space)
void foo(int a, int b, int c, int d) { (void)a; (void)b; (void)c; (void)d; ... }
```

**Flags:** `/Gs0` — forces `__chkstk` probe.

---

## Floating Point / NaN Handling (fp)

| Diff Pattern | Source Lever | Notes |
|---|---|---|
| Extra `jp` (parity) branch on float compare | Use `/fp:fast` | `/fp:precise` adds NaN checks (`jp`). |
| Float compare differs (`ja` vs `jg`) | Rewrite as integer compare | `(int)float1 > (int)float2` avoids FP semantics. |
| SSE vs x87 instruction choice | Use `__m128` / `_mm_*` intrinsics | Forces SSE codegen. |

**Flags:** `/fp:fast` — removes NaN checks; `/fp:precise` (default) — strict IEEE.

---

## Inlining / Call Preservation (inline)

| Diff Pattern | Source Lever | Notes |
|---|---|---|
| Call inlined in original, not in candidate | Single-expression call | `return p->vfunc();` — forces call preservation. |
| Call not inlined in original, but in candidate | Add `__declspec(noinline)` | **Only as last resort** (Q1 debt). |
| Tail call optimized differently | Rewrite as explicit `return` | `return callee();` vs `callee(); return;` |

**Example:**
```cpp
// Before (may inline)
auto result = obj->Method();
return result;

// After (forces call frame)
return obj->Method();  // Single expression
```

**Note:** `/O2` aggressively inlines; `/O1` may preserve calls.

---

## Pointer Aliasing / Optimization (alias)

| Diff Pattern | Source Lever | Notes |
|---|---|---|
| Extra `mov`/`load` in loop | Add `__restrict` to pointer params | Tells compiler no aliasing. |
| Redundant memory loads | Use local variable | `int t = *p; use(t); use(t);` vs `use(*p); use(*p);` |
| Store-forwarding issues | Rewrite with temporaries | Breaks false dependency chains. |

**Example:**
```cpp
// Before
void foo(int* a, int* b) { *a = *b + 1; }

// After (no alias)
void foo(int* __restrict a, int* __restrict b) { *a = *b + 1; }
```

---

## Relocations / External References (reloc)

| Diff Pattern | Source Lever | Notes |
|---|---|---|
| Call target differs (direct vs indirect) | Use correct callee name | `FUN_0xADDR` vs real name. |
| Global address differs | Use real symbol name | `DAT_0xADDR` vs `&g_Global`. |
| Vtable call offset wrong | Fix class layout | Member offset in pack.json must match. |

**Example:**
```cpp
// Before (placeholder)
FUN_140002000(ptr);

// After (real name from pack.json)
UObject::ProcessEvent(ptr);
```

---

## Return Value Handling (ret)

| Diff Pattern | Source Lever | Notes |
|---|---|---|
| `sete al` vs `mov al, 1` | Use `bool` return vs `int` | `bool` → `sete`; `int` → `mov`. |
| `xor eax, eax` vs `mov eax, 0` | Explicit `return 0` | Both work; match original. |
| `setne al` vs `cmp/test + setne` | Rewrite condition | `return ptr != 0` vs `return !!ptr`. |

**Example:**
```cpp
// Original: cmp qword ptr [rcx], 0; setne al; ret
bool IsValid(void* ptr) { return ptr != nullptr; }

// Or (if original uses test)
bool IsValid(void* ptr) { return !!ptr; }
```

---

## Memory Operations (mem)

| Diff Pattern | Source Lever | Notes |
|---|---|---|
| `rep movs` vs `memcpy` call | Use `memcpy` explicitly | Or `__movsb` intrinsic. |
| Byte-by-byte vs word copy | Cast to larger type | `*(uint64_t*)dst = *(uint64_t*)src;`. |
| Unaligned access | Use `__unaligned` keyword | `__unaligned uint64_t*`. |

---

## Control Flow (flow)

| Diff Pattern | Source Lever | Notes |
|---|---|---|
| `jmp` vs `jcc` + fallthrough | Rewrite as `if/else` vs `switch` | |
| Loop inverted (`do-while` vs `while`) | Force `do { } while()` | |
| Jump table vs if-chain | Use `switch` | Compiler chooses jump table for dense cases. |

---

## Quick Reference: Flag Sets

| Flag Set | Use Case |
|---|---|
| `/O2 /GS-` | Default (most functions) |
| `/O2 /GS- /Gs0` | Functions with stack probe (`__chkstk`) |
| `/Od` | Debug/unoptimized (home-store forms, ICU ctors/dtors) |
| `/O1` | Preserve framed calls that `/O2` tail-collapses |
| `/fp:fast` | Float compares without NaN branches |
| `/Ob0` | Disable inlining |
| `/Oy-` | Disable frame pointer omission |

**Accept Also:** Always list alternative flag sets in `pack.json`:
```json
"accept_also": [
  ["/O2", "/GS-", "/Gs0"],
  ["/Od"]
]
```

---

## Debugging Workflow

1. **Run `check.py`** → get diff pattern
2. **Look up pattern** in this document
2. **Try source lever** → edit `starter.cpp`
3. **Re-run `check.py`** → verify improvement
4. **If stuck after 5 tries** → record in `best_attempts.json`, move on

---

## References

- `checker/STANDARDS.md` — Q1-Q14 rules
- `scripts/check.py` — unified verifier
- `scripts/21-relocated-match.py` — COFF relocation patching
- `scripts/13-emulate-func.py` — Unicorn semantic oracle
- MSVC 19.16 codegen docs (internal)

---

*Last updated: 2026-12-18*  
*Add new entries when you discover a new pattern/lever combination.*