// src: reasoned 0x141b788a0 - vtable-slot forwarder
// Result* ReadResult(Result* Out, Provider* Source) { Source->ReadInto(Out); return Out; }
// Evidence (original.asm): rax = [rdx] (vtable), rcx = rdx (this = Source),
// rdx = rcx (Out as 1st arg), call [rax+0x138], return rcx (Out).

struct Result;

// Vtable skeleton: one virtual per slot, slot 39 (+0x138) takes the out-buffer.
struct Provider {
#define V(n) virtual void Slot##n() {}
    V(0)  V(1)  V(2)  V(3)  V(4)  V(5)  V(6)  V(7)  V(8)  V(9)
    V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19)
    V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29)
    V(30) V(31) V(32) V(33) V(34) V(35) V(36) V(37) V(38)
#undef V
    virtual void ReadInto(Result* Out) {}
};

Result* ReadResult(Result* Out, Provider* Source) {
    Source->ReadInto(Out);
    return Out;
}
