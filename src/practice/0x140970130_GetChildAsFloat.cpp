// src: reasoned 0x140970130
// Original size: 40 bytes
// Flags: /O2 /GS-
// Virtual slot 48 (offset 0x180) returns Base*, then virtual slot 0 call returning Base*,
// then (float)(int)ptr conversion via movd+cvtdq2ps.
// Q14: named padding places m_child at its real offset.
// destroy() returns Base* so rax holds result after call, no callee-saved spill needed.

struct Base {
    virtual Base* destroy() { return this; }
#define V(n) virtual void v##n() {}
    V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10)
    V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20)
    V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29) V(30)
    V(31) V(32) V(33) V(34) V(35) V(36) V(37) V(38) V(39) V(40)
    V(41) V(42) V(43) V(44) V(45) V(46) V(47)
    virtual Base* v48();
#undef V
};

struct Outer {
    char m_padding[0x2e8];
    Base* m_child;
};

float GetChildAsFloat(Outer* self) {
    Base* b = self->m_child;
    Base* result = b->v48();
    result = result->destroy();
    return (float)(int)result;
}
