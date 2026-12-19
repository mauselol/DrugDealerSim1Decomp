// src: reasoned 0x140d607b0 - forwards to a virtual slot on an inner object
// (offset 8), caches the 8-byte result through an out pointer, returns it.
// Flags: /O2 /GS-

struct Inner;

using VMethod = void*(__fastcall*)(Inner* self, void* arg3, int arg4);

struct VTable {
    VMethod methods[5];  // slot 4 lives at offset 0x20
};

struct Inner {
    VTable* vtable;
};

struct Outer {
    void* pad0;
    Inner* inner;  // +0x8
};

void** Forward(Outer* self, void** out, void* arg3, int arg4) {
    *out = self->inner->vtable->methods[4](self->inner, arg3, arg4);
    return out;
}
