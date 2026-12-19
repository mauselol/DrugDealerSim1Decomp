// src: reasoned - virtual dispatch through vtable slot 23 with two zero arguments
// Byte-exact at /Od (38/38 bytes). /O2, /O1, /Os, /Ot and /Ox tail-call into a
// 15-byte jmp form (and /O2 with /Ob0, /Oy- or /Gs0 still differ), so the
// original translation unit was built unoptimized.

#define V(n) virtual void v##n() = 0;
struct IObject {
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7)
    V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15)
    V(16) V(17) V(18) V(19) V(20) V(21) V(22)
    virtual void Dispatch(int first, int second) = 0;  // slot 23, offset 0xb8
};
#undef V

void ForwardTwoZeros(IObject* self) {
    self->Dispatch(0, 0);
}
