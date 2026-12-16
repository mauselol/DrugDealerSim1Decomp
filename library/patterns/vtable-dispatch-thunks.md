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
