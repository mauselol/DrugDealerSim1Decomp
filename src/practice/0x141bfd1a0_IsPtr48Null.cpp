// src: reasoned 0x141bfd1a0 - original.bin disassembly
// Original size: 40 bytes
// Flags: /O2 /GS- (the original bytes are the unoptimized /Od shape: home store
// of the incoming pointer plus a branchy bool temp on the stack)
// The object pointer is reloaded from its home slot, a qword field at +0x48 is
// tested, and the resulting bool is returned.

struct FObjectView {
    unsigned char Pad00[0x48];
    void* Ptr48;
};

bool IsPtr48Null(const FObjectView* Self) {
    bool b;
    if (Self->Ptr48 == nullptr)
        b = true;
    else
        b = false;
    return b;
}
