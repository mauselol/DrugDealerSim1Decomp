# Slice-28 notes: 23-byte accessor family and two call wrappers

Evidence: workspace `solve-handoff-slice-28` results (12/12 verified, cl141).

- **/Od home-store setters**: 8 of 12 23-byte functions matched at cl141 **/Od**
  only. Shape `mov [rsp+8],rcx; mov rax,[rsp+8]; <op>; ret`. A void setter ends
  right after the store (no reload); a setter returning `this` reloads it once
  more before `ret` (0x141c55350). /O2 drops the home store.
- **Unused parameters**: declare them, cast `(void)`, and give the right width -
  an unused qword 2nd parameter is homed as `mov [rsp+0x10],rdx` *before* rcx;
  a byte parameter homes as `mov [rsp+0x10],dl`.
- **Interlocked increment**: `_InterlockedExchangeAdd(&count, 1)` reproduces
  `mov eax,1; lock xadd [rcx],eax` (0x141db1620 matcher); `_InterlockedIncrement`
  with an unused result folds to the shorter `lock inc` (17 bytes). When the
  original keeps xadd, spell it as ExchangeAdd.
- **Local aliasing a dead parameter's home slot**: `int local; Sub(&local);`
  where local is never read can put `local` at the home slot of a dead register
  parameter - at 0x141dad1e0 `lea r8,[rsp+0x38]` is `&local` at rdx's home slot,
  with no frame beyond `sub rsp,0x28`.
- **5th stack argument**: zeroing `[rsp+0x20]` before a call (after
  `sub rsp,0x38`) is the 64-bit 5th argument set to 0 (0x141db3270); declare the
  callee's 5th parameter 8 bytes wide or the store becomes a dword.
