// Function: ResetField18  VA: 0x141d2ff20  size: 76  class: unknown (native helper)
// src: reasoned (disassembly: saves and returns the qword at Owner+0x10, writes the dword at Owner+0x18 through Out, then zeros both fields; unoptimized home-store form)
// Status: verified (byte-identical recompile with MSVC v141 cl 19.16.27054 /Od /GS-)
// Original behaviour: returns Owner->Field10, copies Owner->Field18 into *Out, then clears both Owner fields.
//
// Byte match: yes (flags: /Od, original built unoptimized)

namespace dds_practice {

// Minimal named layout of the unknown owner type. Private type until the real class
// lands in shared headers (Q5 debt).
struct FResetField18Owner
{
    unsigned char Pad00[0x10];  // +0x00 .. +0x0f
    void* Field10;              // +0x10
    int Field18;                // +0x18
};

void* ResetField18(FResetField18Owner* Owner, int* Out)
{
    void* Old = Owner->Field10;
    *Out = Owner->Field18;
    Owner->Field10 = 0;
    Owner->Field18 = 0;
    return Old;
}

}  // namespace dds_practice
