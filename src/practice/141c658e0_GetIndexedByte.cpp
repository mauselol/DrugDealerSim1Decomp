// Function: GetIndexedByte  VA: 0x141c658e0  size: 80  class: unknown (native helper)
// src: reasoned (disassembly: wraps the sum of the +0x10 field and the index by the +0x08 limit and returns the byte from the +0x00 array; unoptimized home-store form)
// Status: verified (byte-identical recompile with MSVC v141 cl 19.16.27054 /Od /GS-)
namespace dds_practice {
struct FOwner { const unsigned char* Bytes; int Limit; int Counter; int Offset; };
unsigned int GetIndexedByte(const FOwner* Self, int Index)
{
    int Pos = Self->Offset + Index;
    if (Pos >= Self->Limit)
        Pos = Pos - Self->Limit;
    return Self->Bytes[Pos];
}
}
