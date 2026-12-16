// Function: TakeField00  VA: 0x141c5a750  size: 42  class: unknown (native helper)
// src: reasoned (disassembly: loads the qword at Owner+0, clears it to zero, returns the old value; unoptimized home-store form)
// Status: verified (byte-identical recompile with MSVC v141 cl 19.16.27054 /Od /GS-)
// Original behaviour: clears the 64-bit pointer at offset +0x00 of Owner and returns the previous value.
//
// Byte match: yes (flags: /Od, original built unoptimized)

namespace dds_practice {

// Minimal named layout of the unknown owner type. Private type until the real class
// lands in shared headers (Q5 debt).
struct FTakeField00Owner
{
    void* Field00;   // +0x00
};

void* TakeField00(FTakeField00Owner* Owner)
{
    void* Old = Owner->Field00;
    Owner->Field00 = 0;
    return Old;
}

}  // namespace dds_practice
