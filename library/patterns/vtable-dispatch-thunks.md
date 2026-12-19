# Vtable-dispatch thunks

Shapes (all tail jumps into a virtual slot):
- `mov rax,[rcx]; jmp qword [rax+slot]` - `488b0148ffa0<slot32>`
- `mov rcx,[rcx]; mov rax,[rcx]; jmp qword [rax+slot]` - `488b09488b0148ff60<slot8>`

They match byte-exactly when written as a REAL virtual call against a named vtable skeleton:
```cpp
struct IDispatch { virtual void Slot000(); /* ... one per slot ... */ };
void CallSlot258(IDispatch* Self) { Self->Slot258(); }
```
MSVC then emits the original memory-indirect tail jump. VS2022 may add a REX.W prefix
(`48 ff a0` vs `ff a0`) that the original lacks - verified semantically in that case.

Scratch-register quirk (evidence: 0x141b785c0, size 33): the prologue saves `self`
(rdx) into a scratch register before reusing rdx for arg2. cl141 /O2 consistently
emits `mov r8, rdx` across 5 source spellings + /Gy, while the original image uses
`mov r9, rdx` (`4c 8b ca` vs `4c 8b d2`, one REX bit) - identical semantics,
not reproducible by portable C++, no relocation involved. Verified SEMANTIC by
in-image Unicorn differential (candidate copied to scratch VA, same inputs,
rax == case*0x1111 and zero writes in 8/8 cases).
