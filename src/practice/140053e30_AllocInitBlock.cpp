// Function: AllocInitBlock  VA: 0x140053e30  size: 36  class: unknown (native helper)
// src: reasoned (disassembly of the shipping exe: calls the CRT malloc import with size 0x1f0, returns null on failure, else zeroes the dword at +0x04 and returns the block)
// Status: verified (SEMANTIC 8/8 via Unicorn oracle + candidate harness; RELOCATED_MATCH: all 36 bytes equal after the COFF REL32 relocation is applied to the original malloc thunk target)
// Original behaviour: allocates a 0x1f0-byte block, zeroes the 32-bit field at +0x04,
// and returns the block pointer (null when allocation fails).
//
// Byte match: yes (call displacement is relocation-only)

#include <cstdlib>

namespace dds_practice {

// Minimal named layout of the unknown 0x1f0-byte block (private type, Q5 debt).
struct FAllocBlock
{
    int           Field00;   // +0x00
    int           Field04;   // +0x04
    unsigned char Rest[0x1e8]; // +0x08..0x1f0
};

FAllocBlock* AllocInitBlock()
{
    FAllocBlock* Block = static_cast<FAllocBlock*>(std::malloc(sizeof(FAllocBlock)));
    if (Block == nullptr)
        return nullptr;
    Block->Field04 = 0;
    return Block;
}

}  // namespace dds_practice
