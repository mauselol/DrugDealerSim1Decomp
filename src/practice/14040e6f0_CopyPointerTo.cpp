// Function: CopyPointerTo  VA: 0x14040e6f0  size: 48  class: unknown (native helper)
// src: reasoned (disassembly: loads the pointer at *Source, stores it into *Dest, returns Dest; unoptimized home-store form)
// Status: verified (byte-identical recompile with MSVC v141 cl 19.16.27054 /Od /GS-)
// Original behaviour: copies the 64-bit value addressed by Source into the slot addressed by Dest and returns Dest.
//
// Byte match: yes (flags: /Od, original built unoptimized)

namespace dds_practice {

void** CopyPointerTo(void** Source, void** Dest)
{
    void* Value = *Source;
    *Dest = Value;
    return Dest;
}

}  // namespace dds_practice
