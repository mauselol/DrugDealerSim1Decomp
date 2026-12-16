// Function: ResetField10  VA: 0x141d2b970  size: 76  class: unknown (native helper)
// src: reasoned (disassembly: saves and returns the qword at Owner+0x10, writes the dword at Owner+0x0c through Out, then zeros both fields; unoptimized home-store form)
// Status: verified (byte-identical recompile with MSVC v141 cl 19.16.27054 /Od /GS-)
// Original behaviour: returns Owner->Field10, copies Owner->Field0C into *Out, then clears both Owner fields.
//
// Byte match: yes (flags: /Od, original built unoptimized)

namespace dds_practice {

// Minimal named layout of the unknown owner type. Private type until the real class
// lands in shared headers (Q5 debt).
struct FResetField10Owner
{
    unsigned char Pad00[0x0c];  // +0x00 .. +0x0b
    int Field0C;                // +0x0c
    void* Field10;              // +0x10
};

void* ResetField10(FResetField10Owner* Owner, int* Out)
{
    void* Old = Owner->Field10;
    *Out = Owner->Field0C;
    Owner->Field10 = 0;
    Owner->Field0C = 0;
    return Old;
}

}  // namespace dds_practice
