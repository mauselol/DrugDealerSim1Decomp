// src: reasoned 0x1404e4dc0 - null-checked double-dispatch forwarder.
// Evidence (original.asm, 60 bytes, /O2 /GS-):
//   * vtable slot +0x50 (slot 10) is invoked twice on `this`:
//       - the first result is only null-tested (test rax,rax; je -> epilogue)
//       - the second result becomes `this` for the slot +0x38 (slot 7) call,
//         which receives the saved second parameter in rdx.
//   * `this` and the second parameter stay live across both calls, so they
//     are held in callee-saved rbx / rdi (rbx spilled to the incoming shadow
//     space at [rsp+8], rdi pushed; 0x20 frame for the outgoing call).
// Flags: /O2 /GS-

#define VIRT(n) virtual void slot##n();

struct Handler;

struct Owner {
    VIRT(0) VIRT(1) VIRT(2) VIRT(3) VIRT(4) VIRT(5) VIRT(6)
    VIRT(7) VIRT(8) VIRT(9)
    virtual Handler* FindHandler();   // vtable +0x50 (slot 10)
};

struct Handler {
    VIRT(0) VIRT(1) VIRT(2) VIRT(3) VIRT(4) VIRT(5) VIRT(6)
    virtual void Notify(void* context);   // vtable +0x38 (slot 7)
};

void Dispatch(Owner* self, void* context) {
    if (self->FindHandler() != nullptr) {
        Handler* handler = self->FindHandler();
        handler->Notify(context);
    }
}
