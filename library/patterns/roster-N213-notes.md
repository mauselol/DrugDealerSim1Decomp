# Roster-N213 notes (30-byte slice, 2026-12-16)

12 functions, all 30 bytes. Result: 2 byte MATCH at cl141 /O2, 9 RELOCATED_MATCH with
in-image differentials 8/8 (byte_match=no, SEMANTIC), 1 codegen-only failure.

## FSlateBrush member-assignment wrappers (9x, 30B, RELOCATED_MATCH + 8/8)
Shape at cl141 /O2 /GS- (`..\cpp` files in the solver workspace):
```
push rbx; sub rsp,0x20; mov rbx,rcx; add rcx,<imm32>; call rel32;
mov rax,rbx; add rsp,0x20; pop rbx; ret
```
Source: `Owner* F(Owner* Self, const FSlateBrush& Value) { *(FSlateBrush*)((char*)Self + OFF) = Value; return Self; }`
with `FSlateBrush::operator=` declared out of line. `add rcx,imm32` is used even for
+0x90 (not the imm8 form) - expected cl141 choice for a subobject address.

Addresses / member offsets (all call the same operator= at 0x14032eda0):
0x14081b910 +0x308, 0x14081b930 +0x118, 0x14081b950 +0x90, 0x14081b970 +0xbd0,
0x14081b990 +0x228, 0x14081b9b0 +0xac0, 0x14081b9f0 +0xec8, 0x14081ba10 +0x110,
0x14081ba30 +0x1a0.

The callee 0x14032eda0 is FSlateBrush::operator= - identified from the copied field
pattern (vptr at +0x00 NOT copied; ImageSize +0x08 movsd; Margin +0x10 movups;
FSlateColor +0x20: 16B color, byte color-use rule, TSharedPtr at +0x38/+0x40;
ResourceObject +0x48; ResourceName +0x50; UVRegion (FBox2D) +0x58; draw enums +0x68;
FSlateResourceHandle shared ptr +0x70; bIsDynamicallyLoaded/bHasUObject bits +0x80).
UE4.21 `SlateCore/Public/Styling/SlateBrush.h` is the provenance.

## Virtual dispatch, two-level deref (0x140745420, byte MATCH)
`bool InvokeInnerSlot2(void* Argument, FHolderObject* Holder) { Holder->Inner->Target->Slot2(Argument); return true; }`
The (Argument, Object) parameter order reproduces the `mov r8,rcx; mov rdx,r8`
shuffle. Same family as roster-N138's 0x140745400.

## Member first-slot forward returning the second argument (0x1407f1ec0, byte MATCH)
`void* ForwardToSlot0(FForwardOwner* Self, void* Result) { (*(IInvokable**)((char*)Self + 0x110))->Invoke(); return Result; }`

## Leaf getter codegen gap (0x1407f3c00, failed)
Original `8b813809000085c07e10ffc84863d0488b81300900008b0490c383c8ffc3`:
`mov eax,[rcx+0x938]; test; jle; dec eax; movsxd rdx,eax; mov rax,[rcx+0x930]; mov eax,[rax+rdx*4]; ret; or eax,-1; ret`
cl141 (/O2 and /O1) always fuses the count load into `movsxd rcx,[rcx+0x938]`
and folds the -1 into the addressing (`[rax+rcx*4-4]`). ~25 source spellings probed
(locals, references, `--Count`, ternary, byte arithmetic, 64-bit index, TArray
Last()/Num() models); none reproduce the plain 32-bit load followed by a separate
dec/movsxd. The `or eax,-1` sentinel form appears at /O1. A scan of the exe finds 541
`dec eax; movsxd rdx,eax` sites, so the idiom is common - the fold decision is
context-dependent (likely a different cl 19.x minor or an inlining context in the
original TU). No pdata entry (leaf without unwind info); size 30 confirmed by the
int3 padding at 0x1407f3c1e-1f.

## Differential recipe used for the wrappers
In-image Unicorn: candidate .text at scratch 0x160000000 with every REL32 field
re-patched to the original target (`disp = target - (scratch + field + 4)`), full path
through the real callee, 8 seeded cases. Destination buffer seeded zero; source
seeded with a pattern whose shared-pointer controller slots (+0x40, +0x78) point at a
mapped page holding a large refcount, so the release paths stay mapped. Compares
rax/rbx/rbp/rsi/rdi/r8-r15/rsp and destination/source writes.
