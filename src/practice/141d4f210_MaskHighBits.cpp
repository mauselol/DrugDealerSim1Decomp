// Function: MaskHighBits  VA: 0x141d4f210  size: 53  class: unknown (native helper)
// src: reasoned (disassembly: returns Value & (0xffffffff << ((4 - Index) * 8)); unoptimized home-store form)
// Status: verified (byte-identical recompile with MSVC v141 cl 19.16.27054 /Od /GS-)
// Original behaviour: keeps the high bits of Value using the shifted 0xffffffff mask.
//
// Byte match: yes (flags: /Od, original built unoptimized)

namespace dds_practice {

unsigned int MaskHighBits(unsigned int Value, unsigned int Index)
{
    return Value & (0xffffffffu << ((4 - Index) * 8));
}

}  // namespace dds_practice
