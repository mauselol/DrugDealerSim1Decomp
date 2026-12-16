// Function: SubShiftedOne  VA: 0x141d4e3f0  size: 53  class: unknown (native helper)
// src: reasoned (disassembly: returns Value - (1 << ((4 - Index) * 8)); unoptimized home-store form)
// Status: verified (byte-identical recompile with MSVC v141 cl 19.16.27054 /Od /GS-)
// Original behaviour: subtracts the byte-position mask (1 << ((4 - Index) * 8)) from Value.
//
// Byte match: yes (flags: /Od, original built unoptimized)

namespace dds_practice {

unsigned int SubShiftedOne(unsigned int Value, unsigned int Index)
{
    return Value - (1u << ((4 - Index) * 8));
}

}  // namespace dds_practice
