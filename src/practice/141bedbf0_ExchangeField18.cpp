// Function: ExchangeField18  VA: 0x141bedbf0  size: 50  class: unknown (native helper)
// src: reasoned (disassembly: returns the qword at Owner+0x18 and stores the incoming qword there; unoptimized home-store form)
// Status: verified (byte-identical recompile with MSVC v141 cl 19.16.27054 /Od /GS-)
// Original behaviour: swaps the 64-bit value at offset +0x18 of Owner with Value and returns the previous value.
//
// Byte match: yes (flags: /Od, original built unoptimized)

namespace dds_practice {

// Minimal named layout of the unknown owner type. Private type until the real class
// lands in shared headers (Q5 debt).
struct FExchangeField18Owner
{
    void* Field00;   // +0x00
    void* Field08;   // +0x08
    void* Field10;   // +0x10
    void* Field18;   // +0x18
};

void* ExchangeField18(FExchangeField18Owner* Owner, void* Value)
{
    void* Old = Owner->Field18;
    Owner->Field18 = Value;
    return Old;
}

}  // namespace dds_practice
