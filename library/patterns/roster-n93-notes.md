# Roster-N93 notes (12 functions, all 21 bytes)

Slice: 0x141b03df0..0x141c5a830. Result: 3 byte MATCH, 9 SEMANTIC
relocation-only (patched-cand in-image differentials 8/8 each,
`obj/semantic_diff.py` in that workspace; fresh Uc per run, cand at
0x144000000 with REL32 fields patched to the original targets).

## Byte MATCH
- Virtual slot +0x08 tail dispatch 0x141b28b40 at /O2: receiver is arg2,
  `Receiver->Slot08(Source->Field18, Source->Field10)` reproduces
  `mov rax,[rdx]; mov r9,rdx; mov r8d,[rcx+0x10]; mov rdx,[rcx+0x18];
  mov rcx,r9; jmp [rax+8]` exactly.
- `_InterlockedExchange(long*,long)` at /Od (0x141bec710): home stores +
  `xchg [rcx],eax` = 21B exact; /O2 collapses to 5B. Signature must be
  `long`, not `int`.
- Return-1 3-arg at /Od (0x141c5a830): matches only as `int` return
  (`mov eax,1`); a `bool` return emits `mov al,1` at /Od.

## Relocation-only (SEMANTIC)
- Null-guard tail invoke 0x141b03df0: early-return form
  `if (!Inner) return 99; return Callee(Inner,Count);` emits the orig
  `jne tail; lea eax,[rcx+0x63]; ret` (rcx==0 on the null path); the
  if-nonnull form emits a jne-layout 19B instead. first_diff 0x11.
- Error-table getter 0x141b10030: `Table[2-Code]` over the zlib-style
  strings at 0x142868b70 (index 0 = "need dictionary"); first_diff 0xa.
- Call-frame singleton forwarder 0x141b125d0: first_diff 0x5 (call) and
  0x11 (jmp); getter entry patched to `mov rax,imm64; ret` in-emulator,
  stop at consumer entry.
- IlmThread Mutex/Semaphore complete-destructor bodies 0x141b39650 /
  0x141b39870 at /O2: vtable lea + IAT tail jmp (DeleteCriticalSection
  slot 0x141ea2690, CloseHandle slot 0x141ea2240, PE-import resolved);
  explicit body form used because a real destructor definition also
  emits its scalar-deleting sibling into the same .text.
- ICU complete-destructor bodies 0x141bc7640 (UObject), 0x141c446a0
  (LanguageBreakEngine), 0x141c446c0 (LanguageBreakFactory),
  0x141c58110 (DictionaryMatcher) at /Od: home-store vptr reset,
  first_diff 0xd (lea disp); each is called by its scalar-deleting
  neighbour (0x1404e4d70 / 0x141c44850 / 0x141c44890 / 0x141c447d0),
  confirming destructor identity. Engine/LanguageBreakFactory code is
  byte-identical except the lea displacement (vtables 0x20 apart).

Stock oracle faults as expected on all 9 (callee/IAT/sentinel-clobber);
the patched-candidate differentials are the evidence. Compile note:
per-file `vcvars64.bat` invocation via a small `.bat` wrapper
(`obj/compile_one.bat`) avoided PowerShell/cmd quoting failures and
Python subprocess quoting of the `(x86)` path.
