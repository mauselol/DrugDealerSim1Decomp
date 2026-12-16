# Roster-N138 notes - 26-byte slice (12 functions)

All 12 assigned functions are exactly 26 bytes. 3 byte-MATCHED at cl141 /O2, 9 are
relocation-only and were SEMANTIC-verified 8/8 with a custom in-image Unicorn oracle
(`oracle2.py`: same PE mapping as the stock script plus per-address modes) against native
C++ harnesses.

## Byte matches (cl141 /O2)
- `0x140a0f780` bit predicate: positive-branch spelling
  `if (v >= 0x80000000u) { v &= 0x7fffffff; if (v != 0x7fffffff) return true; } return false;`
  on `unsigned*` emits `cmp eax,0x80000000; jb false; btr eax,0x1f; cmp eax,0x7fffffff;
  je false; mov al,1; ret; false: xor al,al; ret` - note MSVC turns the mask into
  `btr eax,0x1f` after knowing bit31 set, and shares one false block. The earlier
  `if (v < 0x80000000u) return false;` spelling emits an inverted `jae` and is 25B.
- `0x1409062d0` shared-pointer copy: `struct FSharedPtr { void* Object; FRefCountedObject* Reference; };`
  `CopySharedPtr(const FSharedPtr* In, FSharedPtr* Out)` with
  `Out->Object = In->Object; Ref = In->Reference; Out->Reference = Ref; if (Ref) ++Ref->ReferenceCount; return Out;`
  - orig has rcx=source, rdx=dest, returns rdx; the reversed (Out, In) order swaps the
  first two loads (first_diff 0x2).
- `0x140745400` third virtual slot dispatch returning true:
  `bool InvokeThirdSlot(void* Argument, IInvokeTarget* Object) { Object->Slot2(Argument); return true; }`
  - the `(Argument, Object)` parameter order is what produces
  `mov rax,[rdx]; mov r8,rdx; mov rdx,rcx; mov rcx,r8; call [rax+0x10]`; with Object first
  the r8/rbx shuffle disappears (17B). Indirect vtable call carries no relocation.

## Relocation-only shapes (SEMANTIC, byte_match=no)
- `_wtoi`/`_wtoi64` setters `0x140712b00/b20/0x14072a770`: explicit
  `extern "C" __declspec(dllimport) int __cdecl _wtoi(const wchar_t*);` reproduces the
  `ff 15` IAT call (plain `<stdlib.h>` under /MT gives a direct call / LNK4217). IAT slots:
  `0x141ea3278` = _wtoi, `0x141ea3270` = _wtoi64 (resolve by reading the on-disk slot qword =
  hint/name RVA). Oracle recipe: patch the slot to a scratch page holding `ret`, hook that
  address, parse the wide string in Python (skip space, sign, digits, `&0xffffffff`), set rax,
  then `rip=[rsp]; rsp+=8`. Harness links /MD and uses the real CRT function; 8 wide-string
  cases equal (writes only - the functions are void).
- Four 26B forwarding wrappers `0x140a10f30/90/b0/0x140a11870`:
  `void* W(void* a, void* b, void* c, void* d) { Callee(a, b, d); return b; }` emits
  `push rbx; sub rsp,0x20; mov r8,r9; mov rbx,rdx; call; mov rax,rbx; add rsp,0x20; pop rbx; ret`
  - only the call disp32 differs. Oracles entry-hook the callee (skip + record rcx/rdx/r8),
  since the real callees fault under emulation; forwarded regs and rax equal in 8/8.
- `0x1407eabd0` member guard `if (Object == g_SentinelObject) return; ReleaseObject(Object, Context);`
  (fields Context +0x8, Object +0x10, vtable +0x0) tail-jumps to the release. Oracle patches the
  global per case so even cases take the early return and odd cases stop at the tail target;
  both paths 8/8.
- `0x14081b4c0` `bool F(void* unused, void* second) { ForwardWithData(second, &g_ForwardData); return false; }`
  - lea disp32 + call rel32; oracle entry-hooks the callee, normalises the global address
  (`0x142b85f28` vs harness `&g_ForwardData`), al=0 in 8/8.

## General
- For 26B wrapper-style functions the byte prefix is often EXACT except the one rel32 field;
  `ddscheck compare` then reports `instructions identical-in-order = all`, which is the
  signal to go semantic instead of iterating the source.
- The stock oracle cannot run any of these 9 (IAT slots hold hint/name RVAs; callees fault
  on unseeded pointers). Per-mode arg/buffer seeding is required - document each scheme in
  both the oracle and the harness.
