// src: reasoned 0x141ca0080 - original.bin disassembly
// Original size: 39 bytes
// Flags: /O2 /GS- (the original bytes are the unoptimized /Od shape: home store
// of the incoming pointer plus a branchy bool temp on the stack)
// The object pointer is reloaded from its home slot, the dword field at +0x0c is
// compared with 2, and the resulting bool is returned.
// Q8 evidence: byte MATCH at cl141 /Od /GS- (see best_attempts.json); /O2 folds
// this to an 8-byte cmp/sete.

struct FObjectView {
    unsigned char Pad00[0x0c];
    int Mode0C;
};

bool IsModeTwo(const FObjectView* Self) {
    bool b;
    if (Self->Mode0C == 2)
        b = true;
    else
        b = false;
    return b;
}
