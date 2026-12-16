// Function: GetElementAt  VA: 0x14040b4e0  size: 43  class: unknown (native helper)
// src: reasoned (disassembly: returns the int* at Owner+0x00 plus Index * 4; unoptimized home-store form)
// Status: verified (byte-identical recompile with MSVC v141 cl 19.16.27054 /Od /GS-)
// Original behaviour: reads the 64-bit pointer stored at +0x00 of Owner, treats it as
// an int array, and returns the address of the element at Index.
//
// Byte match: yes (flags: /Od, original built unoptimized)

namespace dds_practice {

// Minimal named layout of the unknown owner type. Private type until the real class
// lands in shared headers (Q5 debt).
struct FIntArrayOwner
{
    int* Data;   // +0x00
};

int* GetElementAt(const FIntArrayOwner* Owner, int Index)
{
    int* Data = Owner->Data;
    return &Data[Index];
}

}  // namespace dds_practice
