// Function: GetField  VA: 0x141c3d1f0  size: 56  class: unknown (native helper)
// src: reasoned (disassembly: reads the pointer at +0x10, returns zero when null, else the dword it points to; unoptimized home-store form)
// Status: verified (byte-identical recompile with MSVC v141 cl 19.16.27054 /Od /GS-)
// Original behaviour: returns the dword pointed to by the field at +0x10, or zero when that pointer is null.
//
// Byte match: yes (flags: /Od, original built unoptimized)

namespace dds_practice {

struct FFieldOwner
{
    char Pad0[0x10];
    int* Field10;
};

int GetField(const FFieldOwner* Self)
{
    int Result = 0;
    int* P = Self->Field10;
    if (P != nullptr)
        Result = *P;
    return Result;
}

}  // namespace dds_practice
