// Function: ReadPacked16  VA: 0x141c2cd20  size: 119  class: unknown (native helper)
// src: reasoned (disassembly: reads two bytes through the +0x00 pointer advancing it twice, maps the 0xF6 escape pair by swapping in the second byte, returns (high << 8) | low; unoptimized home-store form)
// Status: verified (byte-identical recompile with MSVC v141 cl 19.16.27054 /Od /GS-)
namespace dds_practice {
struct FReader { const unsigned char* Ptr; };
unsigned int ReadPacked16(FReader* Self)
{
    unsigned char High = *Self->Ptr;
    Self->Ptr = Self->Ptr + 1;
    unsigned char Low = *Self->Ptr;
    Self->Ptr = Self->Ptr + 1;
    if (High == 0xF6)
    {
        High = Low;
        Low = 0;
    }
    return ((unsigned int)High << 8) | Low;
}
}
