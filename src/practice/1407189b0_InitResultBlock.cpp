// Function: InitResultBlock  VA: 0x1407189b0  size: 40  class: unknown (native helper)
// src: reasoned (disassembly: mov dword ptr [rdx], -1; clears 24 bytes from +0x04..+0x1b; leaf function, no calls or relocations)
// Status: verified (SEMANTIC 8/8: Unicorn oracle vs candidate .text differential, rax and output buffer writes identical)
// Original behaviour: sets the 32-bit field at +0x00 to -1 and clears the six 32-bit
// fields at +0x04..+0x18. The first parameter (RCX) is not read.
//
// Byte match: no (codegen-only mismatch: original materialises the 16-byte zero tail
// through an rsp+0x0c stack temporary; the candidate uses direct zero stores)

namespace dds_practice {

// Minimal named layout of the unknown 0x1c-byte result block. Private type until
// the real class lands in shared headers (Q5 debt).
struct FResultBlock
{
    int Field00;   // +0x00
    int Field04;   // +0x04
    int Field08;   // +0x08
    int Field0C;   // +0x0c
    int Field10;   // +0x10
    int Field14;   // +0x14
    int Field18;   // +0x18
};

void InitResultBlock(void* Owner, FResultBlock* Out)
{
    (void)Owner;
    Out->Field00 = -1;
    Out->Field04 = 0;
    Out->Field08 = 0;
    Out->Field0C = 0;
    Out->Field10 = 0;
    Out->Field14 = 0;
    Out->Field18 = 0;
}

}  // namespace dds_practice
