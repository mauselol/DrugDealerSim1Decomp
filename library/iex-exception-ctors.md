# Iex::E*Exc complete-object ctors (DDS1 21247724)

## Pattern
All 12 `Iex::E*Exc::E*Exc()` complete-object constructors (VA 0x141e3f940..0x141e3fb50, size 33) share identical codegen:
```
push rbx; sub rsp, 0x20; mov rbx, rcx; call Iex::ErrnoExc::ErrnoExc;
lea rax, [<class>::vftable]; mov [rbx], rax; mov rax, rbx;
add rsp, 0x20; pop rbx; ret
```
They chain to the shared base ctor `Iex::ErrnoExc::ErrnoExc` (FUN_141e3efa0) and store the class vftable at *this.

## Codegen notes (MSVC 14.16 /O2 /GS-)
- Base ctor must be external (another TU / not defined in the cpp) so MSVC emits a real `call` (rel32 relocation) instead of inlining/eliding it.
- The base class `Iex::ErrnoExc` must be polymorphic (a virtual member such as `what()`) so the derived vftable exists, but must NOT have a virtual destructor — MSVC 14.16 emits a ctor-EH dispatcher (`test dl,1 ... call`) for polymorphic classes with virtual dtor, which does not appear in the original.
- Result: 33 bytes identical to original modulo 2 COFF relocations (rel32 call + RIP-relative lea). Raw .obj can never byte-match → relocation-only case.

## Verification
- `21-relocated-match.py`: RELOCATED_MATCH for all 12 (patched call->0x141e3efa0, lea->class vftable; 33/33 bytes byte-identical after relocation patching; raw candidate differs only at the 2 relocation fields, first_diff=0xa).
- Unicorn oracle (`13-emulate-func.py`): blocked at the base-ctor callee (std::string init reads unmapped under emulation); no behavioural divergence possible because instructions are identical modulo relocations.
- Recorded as `verified`, `byte_match=no`, notes begin `SEMANTIC:` and end `tools=...`.

## Addresses
0x141e3f940 EfaultExc, 0x141e3f970 EbigExc, 0x141e3f9a0 EhostunreachExc,
0x141e3f9d0 EidrmExc, 0x141e3fa00 EilseqExc, 0x141e3fa30 EinprogressExc,
0x141e3fa60 EintrExc, 0x141e3fa90 EinvalExc, 0x141e3fac0 EioExc,
0x141e3faf0 EisconnExc, 0x141e3fb20 EisdirExc, 0x141e3fb50 EloopExc.
