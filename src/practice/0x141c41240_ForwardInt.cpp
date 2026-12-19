// src: reasoned - virtual dispatch through vtable slot 9 forwarding one int argument
// Byte-exact at /Od (38/38 bytes). Optimized builds tail-call into a 15-byte jmp
// form, so the original translation unit was built unoptimized.

#define V(n) virtual void v##n() = 0;
struct IObject {
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7)
    V(8)
    virtual void Dispatch(int value) = 0;  // slot 9, offset 0x48
};
#undef V

void ForwardToSlot9(IObject* self, int value) {
    self->Dispatch(value);
}
