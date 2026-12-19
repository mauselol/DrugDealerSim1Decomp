// src: reasoned 0x1409843e0
// Original size: 35 bytes
// Flags: /O2 /GS-
// Virtual method at vtable slot 31 (offset 0xf8). char return for cmp al,1.

#define V(n) virtual void v##n() {}
struct SomeClass {
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9)
    V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19)
    V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29)
    V(30)
    virtual char v31() { return 0; }
};
#undef V

int GetSlotResultPriority(SomeClass* self) {
    return self->v31() == 1 ? 16 : 128;
}
