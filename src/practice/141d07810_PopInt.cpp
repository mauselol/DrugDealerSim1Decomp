// Function: PopInt  VA: 0x141d07810  size: 77  class: unknown (native helper)
// src: reasoned (disassembly: decrements the count at +0x08 when positive and returns the popped int from the +0x18 array; unoptimized home-store form)
// Status: verified (byte-identical recompile with MSVC v141 cl 19.16.27054 /Od /GS-)
namespace dds_practice {
struct FOwner { char Pad[8]; int Count; char Pad2[0x0c]; int* Items; };
int PopInt(FOwner* Self)
{
    int Result = 0;
    if (Self->Count > 0)
    {
        Self->Count = Self->Count - 1;
        Result = Self->Items[Self->Count];
    }
    return Result;
}
}
