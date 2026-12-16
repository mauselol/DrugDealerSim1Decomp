// Function: ExchangeField28  VA: 0x141bedc30  size: 50  class: unknown (native helper)
// src: reasoned (disassembly: returns the qword at Owner+0x28 and stores the incoming qword there; unoptimized home-store form)
// Status: verified (byte-identical recompile with MSVC v141 cl 19.16.27054 /Od /GS-)
// Original behaviour: swaps the 64-bit value at offset +0x28 of Owner with Value and returns the previous value.
//
// Byte match: yes (flags: /Od, original built unoptimized)

namespace dds_practice {

// Minimal named layout of the unknown owner type. Private type until the real class
// lands in shared headers (Q5 debt).
struct FExchangeField28Owner
{
    void* Field00;   // +0x00
    void* Field08;   // +0x08
    void* Field10;   // +0x10
    void* Field18;   // +0x18
    void* Field20;   // +0x20
    void* Field28;   // +0x28
};

void* ExchangeField28(FExchangeField28Owner* Owner, void* Value)
{
    void* Old = Owner->Field28;
    Owner->Field28 = Value;
    return Old;
}

}  // namespace dds_practice
