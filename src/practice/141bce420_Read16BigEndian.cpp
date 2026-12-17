// Function: Read16BigEndian  VA: 0x141bce420  size: 70  class: unknown (native helper)
// src: reasoned (disassembly: reads the byte pair at 2*index from the pointer at +0x00 and returns (first << 8) | second; unoptimized home-store form)
// Status: verified (byte-identical recompile with MSVC v141 cl 19.16.27054 /Od /GS-)
namespace dds_practice {
struct FReader { const unsigned char* Data; };
unsigned int Read16BigEndian(const FReader* Self, int Index)
{
    const unsigned char* Data = Self->Data;
    return ((unsigned int)Data[Index * 2] << 8) | Data[Index * 2 + 1];
}
}
