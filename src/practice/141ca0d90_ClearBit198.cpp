// Function: ClearBit198  VA: 0x141ca0d90  size: 66  class: unknown (native helper)
// src: reasoned (disassembly: clears the bit (Bit) in the dword at Owner+0x198 using ~(1 << Bit); unoptimized home-store form)
// Status: verified (byte-identical recompile with MSVC v141 cl 19.16.27054 /Od /GS-)
// Original behaviour: clears one bit (index Bit) in Owner->Field198; returns void.
//
// Byte match: yes (flags: /Od, original built unoptimized)

namespace dds_practice {

// Minimal named layout of the unknown owner type. Private type until the real class
// lands in shared headers (Q5 debt).
struct FClearBit198Owner
{
    unsigned char Pad00[0x198]; // +0x000 .. +0x197
    unsigned int Field198;      // +0x198
};

void ClearBit198(FClearBit198Owner* Owner, unsigned int Bit)
{
    Owner->Field198 &= ~(1u << Bit);
}

}  // namespace dds_practice
