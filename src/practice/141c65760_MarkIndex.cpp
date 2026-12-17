// Function: MarkIndex  VA: 0x141c65760  size: 98  class: unknown (native helper)
// src: reasoned (disassembly: wraps the sum of the +0x10 field and the index by the +0x08 limit, sets the byte in the +0x00 array, increments the +0x0c counter; unoptimized home-store form)
// Status: verified (byte-identical recompile with MSVC v141 cl 19.16.27054 /Od /GS-)
namespace dds_practice {
struct FOwner { unsigned char* Bytes; int Limit; int Counter; int Offset; };
void MarkIndex(FOwner* Self, int Index)
{
    int Pos = Self->Offset + Index;
    if (Pos >= Self->Limit)
        Pos = Pos - Self->Limit;
    Self->Bytes[Pos] = 1;
    Self->Counter = Self->Counter + 1;
}
}
