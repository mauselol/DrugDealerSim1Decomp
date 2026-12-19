// src: reasoned 0x141d42f50 - original.bin disassembly
// Original size: 40 bytes
// Pack flags: /O2 /GS- - the original bytes are an unoptimized /Od build
// (home store of the register arg + a branchy byte bool temp on the stack).
// Q8 evidence: byte MATCH at cl141 /Od /GS- (see best_attempts.json);
// /O2 folds this to an 8-byte cmp/setne form, so the pack flags cannot
// reproduce the home-store + branchy-bool shape from any source spelling.
//
// Returns true when the pointer field at +0x20 is non-null. The /Od build
// materialises the bool through a stack temp (mov byte [rsp],imm8;
// movzx eax, byte [rsp]) instead of folding to setne.

struct FObjectView {
    unsigned char Pad00[0x20];
    void* Child20; // pointer field at offset 0x20
};

bool HasChild(const FObjectView* Self) {
    bool b;
    if (Self->Child20 != nullptr)
        b = true;
    else
        b = false;
    return b;
}
