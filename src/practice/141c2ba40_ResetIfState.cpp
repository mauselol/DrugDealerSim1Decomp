// Function: ResetIfState  VA: 0x141c2ba40  size: 73  class: unknown (native helper)
// src: reasoned (disassembly: when the state field at +0x6c equals 1, clears the inner pointer's +0x48, +0x4c dwords and +0x40 byte; unoptimized home-store form)
// Status: verified (byte-identical recompile with MSVC v141 cl 19.16.27054 /Od /GS-)
namespace dds_practice {
struct FInnerBlock { char Prefix[0x40]; unsigned char Flag40; char Pad1[7]; int Field48; int Field4C; };
struct FOwner { char Prefix[0x50]; FInnerBlock* Inner; char Pad1[0x14]; int State; };
void ResetIfState(const void* Unused, FOwner* Self)
{
    (void)Unused;
    if (Self->State == 1)
    {
        FInnerBlock* Inner = Self->Inner;
        Inner->Field48 = 0;
        Inner->Field4C = 0;
        Inner->Flag40 = 0;
    }
}
}
