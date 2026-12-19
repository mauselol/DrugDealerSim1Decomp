// src: reasoned 0x141c996c0 - original.bin disassembly
// Original size: 40 bytes
// Flags: /O2 /GS- (the original bytes are the unoptimized /Od shape: home store
// of the incoming pointer plus a branchy bool temp on the stack)
// The object pointer is reloaded from its home slot, the pointer field at +0x18
// is tested against null, and the resulting bool is returned.
// Q8 evidence: byte MATCH at cl141 /Od /GS- (see best_attempts.json); /O2 folds
// this to an 8-byte test/sete.

struct FObjectView {
    unsigned char Pad00[0x18];
    void* Child18;
};

bool HasNoChild(const FObjectView* Self) {
    bool b;
    if (Self->Child18 == nullptr)
        b = true;
    else
        b = false;
    return b;
}
