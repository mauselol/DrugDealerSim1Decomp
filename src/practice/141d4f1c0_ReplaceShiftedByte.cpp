// Function: ReplaceShiftedByte  VA: 0x141d4f1c0  size: 80  class: unknown (native helper)
// src: reasoned (disassembly: shifts Index to (4 - Index) * 8, clears that shifted byte in Value with (0xffffff00 << shift), ORs in (NewValue << shift); unoptimized home-store form)
// Status: verified (byte-identical recompile with MSVC v141 cl 19.16.27054 /Od /GS-)
// Original behaviour: replaces one shifted byte of Value with NewValue.
//
// Byte match: yes (flags: /Od, original built unoptimized)

namespace dds_practice {

unsigned int ReplaceShiftedByte(unsigned int Value, unsigned int Index, unsigned int NewValue)
{
    Index = (4 - Index) * 8;
    return (Value & (0xffffff00u << Index)) | (NewValue << Index);
}

}  // namespace dds_practice
