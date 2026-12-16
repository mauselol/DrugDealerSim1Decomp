# Flag / bit accessors

Shapes:
- test + setne: `cmp byte [rcx+off],0; setne al; ret` (`80793f000f95c0c3`)
- test bit: `test byte [rcx+8],0x30; setne al; ret` (`f64108300f95c0c3`)
- set: `or byte [rcx+off],imm8; ret` (`8089cb06000001c3` = or [rcx+0x6cb],1)
- clear: `and byte [rcx+off],imm8; ret` (`80a1a8000000fdc3` = and [rcx+0xa8],0xfd)
- bitfield read: `movzx eax,byte [rcx+0x31]; shr al,2; and al,1; ret`

C++ recipes:
```cpp
bool IsFlagSet(const FView* Self) { return Self->bFlag != 0; }        // -> cmp/setne, not movzx
void SetFlag(FView* Self) { Self->Flags |= 1; }
void ClearFlag(FView* Self) { Self->Flags &= ~2u; }
bool Bit2(const FView* Self) { return (Self->Bits >> 2) & 1; }
```
Gotcha: `return Self->bFlag;` on a bool field compiles to `movzx eax,[..]; ret` (5 bytes) -
the original 8-byte form needs the explicit `!= 0` comparison.
Slice-5 (0x14140da20, 0x141422900): indexed bit clear/set with guard `if ((int)Index < 0x20)` and plain `*Flags &= ~(1u << Index)` / `*Flags |= (1u << Index)` (NO `& 0x1f` mask) emit the exact 13-byte btr/bts form `83fa20 7d07 8b01 0fb3d0/0fabd0 8901 c3` and byte-MATCH at cl141 /O2. Adding `& 0x1f` emits an extra `and edx,0x1f` (16 bytes, first_diff 0x5).
Slice-5 (0x1412dade0): bit-6 getter `(byte >> 6) & 1` on a field byte emits `movzx eax,byte [rcx+0x7a6]; shr al,6; and al,1; ret` and byte-MATCHES.
Slice-6 (0x1415be1d0): indexed byte store with unsigned guard `if (Index < 32)` (Index unsigned) emits `cmp edx,0x20; jae` but plain `Bytes[Index]` then emits `mov eax,edx` (12 B, first_diff 0x4), while `Bytes[(int)Index]` emits the exact `movsxd rax,edx; mov [rax+rcx],r8b` 13-byte MATCH at cl141 /O2. Plain signed int Index instead emits `jge` (first_diff 0x3). Probes A/B/C all emit the same exact bytes.
Slice-6 double copy-out (0x141424080/0x1414240c0/0x141424100/0x141424110): `_mm_load_sd`/`_mm_store_sd` intrinsic form byte-MATCHES at cl141 /O2 for offsets 0x28/0x60/0x20/0x18, same as slice-4 0x140864870.
