// src: reasoned 0x1404dd1d0 - double virtual-dispatch gate (79B)
// Shape: if (gate->slot1()) { if (flag) sink->slot30(payload, this); }
// [this+0x10] -> gate object, slot 1 returns bool in al.
// [this+8]    -> sink object, slot 30 (0xf0/8) takes (payload, this).
// Flags: /O2 /GS-

#define V(n) virtual void v##n() {}

struct IGate {
    V(0)
    virtual bool Accept();  // slot 1
};

struct ISink {
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9)
    V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19)
    V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29)
    virtual void Send(void* payload, void* owner);  // slot 30
};

struct COwner {
    void* field0;   // +0x00
    ISink* sink;    // +0x08
    IGate* gate;    // +0x10
};

void Dispatch(COwner* self, void* payload, bool flag) {
    if (self->gate->Accept() && flag)
        self->sink->Send(payload, self);
}
