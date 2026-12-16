// Function: ClearBit198  VA: 0x141ca0d90  size: 66  class: unknown (native helper)
// src: reasoned (disassembly: computes ~(1 << Bit), clears that mask in the dword at Owner+0x198 and returns the new value; unoptimized home-store form)
// Status: verified (byte-identical recompile with MSVC v141 cl 19.16.27054 /Od /GS-)
// Original behaviour: clears one bit (index Bit) in Owner->Field198 and returns the result.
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

unsigned int ClearBit198(FClearBit198Owner* Owner, unsigned int Bit)
{
    unsigned int Mask = 1;
    Owner->Field198 &= ~(Mask << Bit);
    return Owner->Field198;
}

}  // namespace dds_practice
