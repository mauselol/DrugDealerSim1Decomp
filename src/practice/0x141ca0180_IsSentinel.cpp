// src: reasoned from original.asm
// Q8: original homes rcx (mov [rsp+8],rcx), reloads it from the shadow space
// and materialises the result in a byte stack slot - unoptimized /Od codegen
// (39 bytes exact at cl141 /Od; /O2 collapses it to a 7-byte sete form).
struct FSentinelView {
    void* Owner;   // +0x0 (unread here)
    int   State;   // +0x8  compared against -1
};

unsigned char IsSentinel(FSentinelView* Self) {
    return Self->State == -1;
}
