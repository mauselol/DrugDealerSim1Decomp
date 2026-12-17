// Function: GetFlags  VA: 0x141bcddd0  size: 50  class: unknown (native helper)
// src: reasoned (disassembly: shifts the dword at +0x0c left by one and sets bit 0 when the dword at +0x18 is non-zero; unoptimized home-store form)
// Status: verified (byte-identical recompile with MSVC v141 cl 19.16.27054 /Od /GS-)
// Original behaviour: builds the flag word from the +0x0c field and the non-zero test of the +0x18 field.
//
// Byte match: yes (flags: /Od, original built unoptimized)

namespace dds_practice {

struct FFlagOwner
{
    char Pad0[0xc];
    int Field0C;
    char Pad1[8];
    int Field18;
};

int GetFlags(const FFlagOwner* Self)
{
    int Flags = Self->Field0C << 1;
    if (Self->Field18 != 0)
        Flags |= 1;
    return Flags;
}

}  // namespace dds_practice
