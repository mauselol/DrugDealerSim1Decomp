# Roster-N215 notes (12 x 30-byte Slate subobject copy-assign wrappers, 2026-12-16)

Addresses 0x14081c110..0x14081c2b0 (30 B each), all one shape:

```
push rbx; sub rsp,0x20; mov rbx,rcx; add rcx,<imm32>; call rel32;
mov rax,rbx; add rsp,0x20; pop rbx; ret
```

## Callee identification (field-layout evidence, UE4.21 source)

- 0x14032eda0 = `FSlateBrush::operator=` - copies ImageSize +0x08 (movsd), Margin
  +0x10 (movups), TintColor +0x20 (calls the FSlateColor assign), ResourceObject
  +0x48, ResourceName +0x50, UVRegion +0x58, a handle at +0x70, flag bits +0x80;
  vptr +0x00 not copied. Matches SlateCore/Public/Styling/SlateBrush.h.
- 0x14032ee60 = `FSlateColor::operator=` - FLinearColor +0x00 (16 B), ColorUseRule
  +0x10 (byte), TSharedPtr LinkedSpecifiedColor +0x18 (refcount at controller +0x08).
  Matches SlateCore/Public/Styling/SlateColor.h.
- 0x1407b94d0 = `FSlateFontInfo::operator=` - FontObject +0x00, FontMaterial +0x08,
  FFontOutlineSettings +0x10, TSharedPtr<const FCompositeFont> +0x38, TypefaceFontName
  +0x48, Size +0x50, FontFallback +0x54. Matches SlateCore/Public/Fonts/SlateFontInfo.h.

## Matching source form (cl141 /O2 /GS-)

```cpp
class FSlateBrush { public: FSlateBrush& operator=(const FSlateBrush& Other); };
struct FUnidentifiedStyleOwner;

FUnidentifiedStyleOwner* CopySubobject2B0Via32eda0(FUnidentifiedStyleOwner* Self, const FSlateBrush& Source)
{
    *(FSlateBrush*)((char*)Self + 0x2b0) = Source;
    return Self;
}
```

- A free function taking (Self, const T& Source) is needed: the source stays in rdx
  untouched, exactly what the original passes to `operator=`. A member-function form
  with `this` also reproduces the bytes, but the cast form is the accepted Q4/Q5 debt
  spelling (the owner type is unknown).
- `add rcx,imm32` (not `lea`) is cl141's choice for the subobject address here, even
  for small offsets - same observation as the N213 note.
- The return `Self` in rax after the call is what forces the `mov rbx,rcx` save.

## Verification (all 12)

- Raw COFF: first_diff 0x11, 9/9 instructions identical-in-order (call rel32 only).
- 21-relocated-match.py: RELOCATED_MATCH for every function (rel32 patched to the
  original callee VA).
- In-image Unicorn differential 8/8 (semdiff.py in the solver workspace): candidate
  .text at scratch 0x160000000, call re-patched to the real callee, fresh Uc per run;
  callee-entry registers + rsp-delta equal, final rax/rbx/rsp equal, destination and
  source buffers equal after the full run. Callee sees rcx=Self+OFF, rdx=Source,
  rsp_delta=-0x30, final rax=Self.
- Stock oracle 13-emulate-func.py: plain cases crash UC_ERR_READ_UNMAPPED inside the
  callee (rdx is a raw integer); --seed-args completes with rax=Self and destination
  writes starting at member+0x08.

## Owner classes (unidentified, Q9 debt)

The wrappers serve several different Slate style owners, not one class (offsets such
as 0x280/0x2b0 are 0x30 apart, less than one FSlateBrush). One owner seen in the
callers is polymorphic: vtable 0x1420aad98, deleting destructor frees 0x4d0 bytes,
vtable slot 1 enumerates brush members at +8 + k*0x88. Real class/field names need
reflection or RTTI that this binary does not carry (UE builds with /GR-).
