# Roster-J notes (12 functions, all 11 bytes)

Slice: 0x141761700..0x141b396c0. Result: 7 byte MATCH at cl141 `/O2 /GS-`,
5 relocation-only (RELOCATED_MATCH via 21-relocated-match.py + in-image
differential 5/5). OpenEXR 1.7.1 / IlmBase 1.0.3 code in the second half
(UE4.21 `Engine/Source/ThirdParty/openexr` sources cited in the cpp headers).

## Byte-matched forms (cl141 /O2)
- Predicate `*(int*)((char*)p+0x6d0) == 3` -> `cmp dword [rcx+0x6d0],3; sete al; ret`.
- Field setter `*(int*)((char*)p+0x104) = 0x10` -> `mov dword [rcx+0x104],0x10; ret`.
- `__m128` copy through pointers -> `movups xmm0,[rdx]; movups [rcx+0xf8],xmm0; ret`
  (plain pointer deref, no intrinsics needed beyond the type).
- `*(int*)(*table + *(int*)(index+4))` -> `movsxd rdx,[rdx+4]; mov rax,[rcx]; mov eax,[rax+rdx]; ret`.
- Virtual-dispatch tail thunks (0x141b251a0/0x141b25500, Imf::Compressor::compressTile/
  uncompressTile): a REAL virtual call in tail position with `Imath::Box2i range`
  passed by value emits exactly `mov r10,[rcx]; mov r9d,[r9+4]; jmp [r10+slot]`.
  range.min.y is the HIGH dword of r9 because the first 8 bytes of Box2i (min) ride
  in r9; the stack args of the wrapper stay in place for the tail jump.

## Null-check polarity
`return p ? *p : 0;` emits je-load-first (`74 03 8b 01 c3 33 c0 c3`); the original
form `if (p == nullptr) return 0; return *p;` emits the observed
`75 03 33 c0 c3 8b 01 c3` (jne over the null-return block). Opposite of the
slice-8 finding in relocation-only-failures.md - always try both polarities.

## Relocation-only forms (verified SEMANTIC)
- Base-object vtable reset in dtors (`lea rax,[rip+vftable]; mov [rcx],rax; ret`):
  single REL32 against `??_7<Class>@...6B@`. 21-relocated-match patches it to the
  original target -> RELOCATED_MATCH 11/11; in-image differential (cand at
  0x150000000, REL32 re-targeted) gives equal rax + equal 8-byte store at [this].
  Vtable identity cross-check for free: read the game vtable at the target VA -
  0x14286c448 (Compressor) holds the compressTile thunk at +0x18 and the
  uncompressTile thunk at +0x28; slot 0 is the scalar deleting dtor.
- `add rcx,8; jmp [rip+__imp_EnterCriticalSection/LeaveCriticalSection]`
  (IlmThread::Mutex lock/unlock, _mutex is a CRITICAL_SECTION at +8 behind the
  virtual dtor vptr): stock oracle executes the unbound IAT RVA as a VA
  (UC_ERR_FETCH_UNMAPPED rip 0x2b48250/0x2b48268). Stop-at-tail-target
  differential: both runs stop with rcx=this+8 and equal rdx/r8/r9.

## Scratch-placement pitfall (re-confirmed)
`--patched-out` bytes from 21-relocated-match are patched for the ORIGINAL VA.
Placing them at a scratch VA without re-targeting the REL32 silently resolves
`lea`/`jmp [rip]` to scratch+disp (observed: wrong vtable store, unmapped IAT read).
Re-patch `disp = target - (scratch + insn_end_off)` before the differential.
