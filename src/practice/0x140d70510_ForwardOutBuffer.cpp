// src: reasoned 0x140d70510 - virtual-call forwarder: zero-inits a 16-byte
// out buffer, dispatches through vtable slot 45 (0x168), returns the buffer.
// Flags: /O2 /GS-

struct OutBuffer {
    void* first;
    void* second;
};

using VMethod = void(__fastcall*)(void* self, OutBuffer* out);

struct VTable {
    VMethod methods[46];  // slot 45 lives at offset 0x168
};

struct Self {
    VTable* vtable;
};

OutBuffer* Forward(Self* self, OutBuffer* out) {
    out->first = nullptr;
    out->second = nullptr;
    self->vtable->methods[45](self, out);
    return out;
}
