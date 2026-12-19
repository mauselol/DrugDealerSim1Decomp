// src: reasoned - original.asm 0x140458f70 (76B). Loads Inner* at this+0x48,
// then calls the same virtual method twice (vtable slot 2 at +0x10) with the
// object in rcx and a stack out-parameter in rdx. The first result's int at [0]
// is converted to float and kept in xmm6 across the second call; the second
// result's int at [4] is the denominator. Returns the quotient in xmm0.

#define V(n) virtual void v##n() {}

struct FIntPoint { int X; int Y; };

struct Inner {
    V(0) V(1)
    virtual FIntPoint* Get(FIntPoint* out); // vtable slot 2 at +0x10
};

struct Outer {
    char Pad[0x48];   // +0x00..+0x47 unknown
    Inner* Object;    // +0x48: queried object
};

float AspectRatio(Outer* self) {
    Inner* obj = self->Object;
    FIntPoint first, second;
    float num = (float)obj->Get(&first)->X;
    float den = (float)obj->Get(&second)->Y;
    return num / den;
}
