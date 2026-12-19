// src: reasoned 0x141b26df0 - forwards a byte field through a virtual slot
// Original: 40 bytes, /O2 /GS-
// Shape: v = from->byte8; to->v1(&v, 1);   (slot 1 = vtable+8)

struct DispatchTarget {
    virtual void v0() {}
    virtual void v1(unsigned char* value, int flag) {}
    virtual void v2() {}
    virtual void v3() {}
};

struct ByteSource {
    void* Unknown0;        // 0x00
    unsigned char value;   // 0x08
};

void ForwardByte(ByteSource* from, DispatchTarget* to) {
    unsigned char copy = from->value;   // src: reasoned  movzx eax, byte [rcx+8]
    to->v1(&copy, 1);                   // src: reasoned  call [rax+8] with rdx=&copy, r8d=1
}
