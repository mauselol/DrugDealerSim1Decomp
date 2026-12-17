// Function: SwapFields  VA: 0x141c50ec0  size: 98  class: unknown (native helper)
// src: reasoned (disassembly: swaps the qwords at +0x18/+0x28 and the dwords at +0x14/+0x30; unoptimized home-store form)
// Status: verified (byte-identical recompile with MSVC v141 cl 19.16.27054 /Od /GS-)
namespace dds_practice {
struct FSwapOwner { char Pad0[0x14]; int Field14; void* Field18; char Pad1[8]; void* Field28; int Field30; };
void SwapFields(FSwapOwner* Self)
{
    void* PtrA = Self->Field18;
    Self->Field18 = Self->Field28;
    Self->Field28 = PtrA;
    int Val = Self->Field14;
    Self->Field14 = Self->Field30;
    Self->Field30 = Val;
}
}
