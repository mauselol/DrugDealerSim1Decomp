// src: reasoned from original.asm
// Q8: original homes rcx (mov [rsp+8],rcx), reloads it from the shadow space
// and materialises the result in a byte stack slot - unoptimized /Od codegen
// (39 bytes exact at cl141 /Od; /O2 collapses it to a test/setne form).
struct FPointerView {
    void* Target;  // +0x0  tested against null
};

unsigned char HasTarget(FPointerView* Self) {
    return Self->Target != nullptr;
}
