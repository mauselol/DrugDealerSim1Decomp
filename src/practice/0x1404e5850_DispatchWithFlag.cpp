// src: reasoned 0x1404e5850 - null-checked double-dispatch forwarder (bool arg).
// Evidence (original.asm, 61 bytes, /O2 /GS-):
//   * vtable slot +0x50 (slot 10) is invoked twice on `this`:
//       - the first result is only null-tested (test rax,rax; je -> epilogue)
//       - the second result becomes `this` for the slot +0x40 (slot 8) call.
//   * the second parameter is a byte-sized flag: it enters as dl and is kept
//     zero-extended (movzx edi, dl at entry; movzx edx, dil before the call),
//     so it lives across both calls in callee-saved rbx / rdi (rbx spilled to
//     the incoming shadow space at [rsp+8], rdi pushed; 0x20 frame).
// Flags: /O2 /GS-

#define VIRT(n) virtual void slot##n();

struct Handler;

struct Owner {
    VIRT(0) VIRT(1) VIRT(2) VIRT(3) VIRT(4) VIRT(5) VIRT(6)
    VIRT(7) VIRT(8) VIRT(9)
    virtual Handler* FindHandler();   // vtable +0x50 (slot 10)
};

struct Handler {
    VIRT(0) VIRT(1) VIRT(2) VIRT(3) VIRT(4) VIRT(5) VIRT(6) VIRT(7)
    virtual void Notify(bool flag);   // vtable +0x40 (slot 8)
};

void Dispatch(Owner* self, bool flag) {
    if (self->FindHandler() != nullptr) {
        Handler* handler = self->FindHandler();
        handler->Notify(flag);
    }
}
