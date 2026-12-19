// src: reasoned - argument-swap vtable forwarder.
//   mov rax,[rdx]        ; load target vtable (2nd arg)
//   mov rdx,rcx ; rcx=r8 ; call [rax+0x108]  ; target->slot33(self)
//   mov rax,rbx          ; return self (rbx preserves it across the call)
// 0x108 / 8 = vtable slot 33.

class Source;

class Target {
public:
    // Interface slots 0..32 (bodies irrelevant; only the slot index matters).
#define V(n) virtual void v##n();
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7)
    V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15)
    V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23)
    V(24) V(25) V(26) V(27) V(28) V(29) V(30) V(31)
    V(32)
#undef V
    virtual void Attach(Source* source);  // slot 33 (offset 0x108)
};

Source* Forward(Source* self, Target* target) {
    target->Attach(self);
    return self;
}
