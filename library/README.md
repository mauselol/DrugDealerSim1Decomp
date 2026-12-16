# DDS1 function-solving library

Obsidian-compatible Markdown vault (plain files; agents read it directly with grep/file tools,
humans may open the folder as an Obsidian vault).

## How agents use it
1. BEFORE solving: search it for the shape you see (`grep -ri "<pattern>" library\`), e.g. a
   `setne` getter, a `jmp [rax+slot]` thunk, a rip-relative global accessor.
2. AFTER solving: if you learned something reusable (a codegen quirk, a struct layout, a
   verification trick), add or extend a note - briefly, with an address as evidence.

## Index
- patterns/byte-match-getters.md - one-load getters that match byte-exactly
- patterns/flag-accessors.md - or/and/test bit accessors
- patterns/vtable-dispatch-thunks.md - virtual-call tail jumps
- patterns/tail-call-adapters.md - arg/this adjust + jmp
- patterns/relocation-only-failures.md - why .obj can never match and how to verify instead
- patterns/roster-n54-notes.md - 17-byte heads: null-guard tail-call forwarders, pair-arg vtable dispatch, clamped float/global getters
- patterns/roster-n81-notes.md - 20-byte slice: byte/dword bitfield setters, lock inc refcount copy, 0x50-stride indexed getter, null-guarded vtable slot tail jmp; relocation-only wrapper differential recipe
- patterns/roster-n89-notes.md - 21-byte slice: int-return tail callee preserves branch layout, one-float receiver in positional xmm1, `or eax,-1` idiom, jne to shared continuation head
- patterns/roster-n92-notes.md - 21-byte slice: {ptr,int} sret member getters, /fp:fast NaN-tolerant float compare, /Gs0 chkstk artifact, MSVC always tail-calls a final member call
- patterns/roster-n88-notes.md - 21-byte slice: zero-init field stores, guarded vtable slot 0 / slot 0x248 tail jmps, int copy-outs, fallthrough null getters, IAT-call bool wrapper + tail-forwarder differential recipes
- patterns/roster-n95-notes.md - 21-22-byte slice: /Od home-store ICU empty dtors (real class-dtor form, no trailing reload), function-pointer-table call load order, call+global-double relocation-only, retained-arg wrapper and global-clear disclosed collapses, per-function .text section probe pitfall
- patterns/roster-n93-notes.md - 21-byte slice: lea-99 null tail invoke, zlib error-table getter, call-frame singleton forwarder, IlmThread Mutex/Semaphore destructor bodies (IAT tail), ICU empty complete-destructor bodies at /Od, long _InterlockedExchange /Od match
- patterns/roster-n98-notes.md - 22-byte slice: guarded vtable tail jmps slots +0x40/+0x70/+0x78/+0xe0, flag setters, call-frame pair forwarders, notify tail setters, ntohs uint32-return frame form
- patterns/roster-n99-notes.md - 22-byte slice: lookup cmp/setge-setle predicates to one callee, flagged float getter, 0x90-stride indexed getters, local-pointer store order for lea-vtable+flag-clear, framed-vs-tail virtual invoke honest failure
- patterns/roster-n107-notes.md - 22-byte slice: 3-arg fn-ptr table dispatch in r9, bool-local lea [rsp+0x40] exact form, catch-all rethrow funclets in .text$x (extract that section), retained-arg collapse, chkstk probe fragment
- patterns/roster-n102-notes.md - 22-byte slice: mode 2/4 lea-test guard, fallthrough changed-bool setter layout, chkstk probe entry fragments (hook must pop return addr; rax dead at body)
- patterns/roster-n103-notes.md - 22-byte slice: 11x chkstk probe entry fragments (plain tail jmp, r10/r11/xmm0 in differential), signed-guard 31-entry table getter (cmp 0x1e/ja form, lea relocation-only)
- patterns/roster-n110-notes.md - 23-byte slice: positive-if flag predicate je layout, cmovl edx,eax index-advance, virtual slot +0x80 float ternary, dead [rsp] stack-zero table entries (pattern-seeded semantic), retained-arg call-frame wrapper, global-init lea+call relocation-only
- patterns/roster-n108-notes.md - 22-23-byte slice: Catch_All EH funclets in .text$x section, shuffle-xor custom-ABI tails (shufps source is xmm0), dead shadow-slot store, swap-args tail-jmp collapse
- patterns/roster-n113-notes.md - 23-byte slice: 8B local float-pair buffer allocated at entry+0x10 (lea [rsp+0x38] after sub 0x28), 12-arg unsigned-char stack-byte canonicalization forwarder, guarded vtable slot +0xc8 match
- patterns/roster-n118-notes.md - 23-byte slice: guarded float setters need /fp:fast (NaN-tolerant je), byte setter Field==Value order, virtual slots +0x510/+0x518 fn-ptr-table byte match, GetCurrentThreadId IAT+global patched differential
- patterns/roster-n121-notes.md - 24-byte slice: embedded-subobject slot call MATCH (non-pure skeleton), slot 0x650 = index 202, jne-to-shared-continuation fragments, hoisted local-copy store order, disclosed tail-jmp collapses of framed void forwarders
- patterns/roster-n126-notes.md - 25-byte slice: unaligned packed pair copy-out, fallthrough bool virtual slot 0x230, float entry fragments jne to separately-decompiled continuations (batch decompile merged one 226B body), store+subobject-assign disclosed tail-jmp collapse (cl144 too)
- patterns/roster-n132-notes.md - 25-byte slice: /Gs0 probe+tail-jmp one-op forwarders (lea edx,[rax-0x27]=1 form), probe+indirect slot dispatch (holder +0x70 probe 0x28; holder +8 5-arg probe 0x38 uses r10), flag-setter mem-RMW vs cl141 bts CSE failure
- patterns/roster-n119-notes.md - 24-byte slice: &by-value-param home-slot store before sub, polarity block-layout spellings, call-frame wrapper tail-collapse (rsp_delta -0x30 semantic), dllimport listen IAT relocated match
- patterns/roster-n115-notes.md - 23-byte slice: `>0` vs `>=1` test/cmp threshold, flag-select polarity layout, fallthrough-load count getter, 1-arg retained wrappers keep frame, 20-byte global copy tail-store reorder SEMANTIC, guarded tail-jmp setter
- patterns/roster-n105-notes.md - 22-byte slice: /Gs0 reproduces the 22-byte stack-probe entry block exactly (call __chkstk + jmp both relocation-only); 32-byte pair copy needs ONE aggregate assignment; 5-arg -1 wrapper keeps a 0x38 frame
- patterns/roster-n134-notes.md - 25-byte slice: 24-32B local-buffer frame equivalence (virtual slot +0x48), int-cast index cdqe table getter, explicit dllimport wcslen/_endthreadex ff15 forms
- patterns/roster-n114-notes.md - 23-byte slice: bounded 16-byte pair stores (Slots[Index+1], unsigned guard) byte-match; inline-only members are never emitted; relocation-only in-image differential recipe for wrappers/global getter/IAT init
- patterns/roster-n133-notes.md - 25-byte slice: /Gs0 0x38-probe 5-arg forward uses r10 temp, descending-table (long long) cast form, keyword getters +8, ReverseLowBits MATCH, neg/lea signed-diff increment loop not reproducible by cl141/cl144
- patterns/roster-n144-notes.md - 26-byte slice: single-expression predicate MATCH, framed vtable slot 0x4b8 overload-rename MATCH, singleton slot-0x40 x5 seeded differentials, /O1 keeps guarded-call frame where /O2 tail-collapses, float clamp swapped-block semantic
- patterns/roster-n149-notes.md - 26-byte slice: 12 relocation-only SEMANTIC (probe+/Gs0 tail forwarders with lea r8d,[rax-k] constants, out-slot store wrappers), re-target REL32 for candidate placement VA
- patterns/roster-n150-notes.md - 26-byte slice: six-nullptr field-store MATCH, shared-zero-block flag-setter MATCH, /Gs0 probe + mov rcx,[rcx+0x18] tail-jmp forwarders x10 (hooked stop-at-target differentials)
- patterns/roster-n155-notes.md - 26-byte slice: 4 byte setters /Od MATCH, 6 empty ICU ctors + framed call wrapper + day-count double SEMANTIC relocation-only (identical .obj bytes across ctors), stock-oracle home-store faults re-confirmed
- patterns/roster-n171-notes.md - 27-byte slice: 3 byte MATCH (28B aggregate copy needs __restrict on both pointers to reproduce the hoisted-load schedule; enum-set predicate folds to bt 0x6a; 3 scalar int stores), 5 framed call+tail-jmp wrappers + guard/tail/release/registry-global wrappers RELOCATED_MATCH + in-image differential (semdiff.py recipe, seeded pointer/global slots)
- patterns/roster-n201-notes.md - 29-byte slice: 12 SEMANTIC relocation-only (/Gs0 probe + lea global/callback + tail-jmp forwarders x11, guarded virtual slot +0x18 x1; hooked stop-at-target differentials 8/8)
- patterns/roster-n204-notes.md - 29-byte slice: 12 SEMANTIC relocation-only (/Gs0 probe + lea rdx/rcx/r9 global + tail-jmp forwarders x10 incl. lea-r9 fourth-arg variant invisible in Ghidra, field20-load+xor-r9d forwarders x2; hooked stop-at-target differentials 8/8, 4K page-straddle mem_map pitfall)
- compiler-notes/msvc-quirks.md - VS2022 vs v141 vs original codegen differences
- evidence/provenance-tags.md - allowed `// src:` sources and naming
- tooling/solve-loop-cheatsheet.md - exact commands for the full loop

Keep notes short, factual and evidence-linked (address + observed bytes).
