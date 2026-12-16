// Function: PopEntry  VA: 0x141be3580  size: 79  class: unknown (native helper)
// src: reasoned (disassembly: decrements the count at Owner+0x1f4, takes the 16-byte entry at Owner+0x1f8 + count*0x10, sets byte +0xa to 0x0a and returns the entry; unoptimized home-store form)
// Status: verified (byte-identical recompile with MSVC v141 cl 19.16.27054 /Od /GS-)
// Original behaviour: pops one entry from a fixed-stride table and marks the entry's byte at +0xa as 0x0a.
//
// Byte match: yes (flags: /Od, original built unoptimized)

namespace dds_practice {

// Minimal named layouts of the unknown owner types. Private types until the real
// classes land in shared headers (Q5 debt).
struct FPopEntry
{
    unsigned char Pad00[0x0a];  // +0x00 .. +0x09
    unsigned char Field0A;      // +0x0a
    unsigned char Pad0B[5];     // +0x0b .. +0x0f
};

struct FPopEntryOwner
{
    unsigned char Pad00[0x1f4]; // +0x000 .. +0x1f3
    int Count;                  // +0x1f4
    FPopEntry Entries[1];       // +0x1f8
};

FPopEntry* PopEntry(FPopEntryOwner* Owner)
{
    Owner->Count = Owner->Count - 1;
    FPopEntry* Entry = &Owner->Entries[Owner->Count];
    Entry->Field0A = 0x0a;
    return Entry;
}

}  // namespace dds_practice
