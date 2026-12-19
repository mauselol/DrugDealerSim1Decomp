// src: reasoned 0x141bfea40 - original.bin disassembly
// Original size: 39 bytes
// Flags: /O2 /GS- (the original bytes are the unoptimized /Od shape: home store
// of the incoming pointer plus a branchy bool temp on the stack)
// The object pointer is reloaded from its home slot, a dword field at +0x38 is
// tested, and the resulting bool is returned.

struct FObjectView {
    unsigned char Pad00[0x38];
    int Flags38;
};

bool IsFlags38Clear(const FObjectView* Self) {
    bool b;
    if (Self->Flags38 == 0)
        b = true;
    else
        b = false;
    return b;
}
