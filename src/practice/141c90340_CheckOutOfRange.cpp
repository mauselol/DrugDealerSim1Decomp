// Function: CheckOutOfRange  VA: 0x141c90340  size: 74  class: unknown (native helper)
// src: reasoned (disassembly: loads the dword at +0xc + index*4 and stores 1 through the output argument when it is below the low bound or above the high bound; unoptimized home-store form)
// Status: verified (byte-identical recompile with MSVC v141 cl 19.16.27054 /Od /GS-)
namespace dds_practice {
struct FOwner { char Pad[0xc]; int Values[1]; };
void CheckOutOfRange(const FOwner* Self, int Index, int Low, int High, int* Out)
{
    int Value = Self->Values[Index];
    if (Value < Low || Value > High)
        *Out = 1;
}
}
