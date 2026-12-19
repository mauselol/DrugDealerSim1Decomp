// src: reasoned 0x1412a8b90
// Original size: 35 bytes; flags: /O2 /GS-
// Disassembly shows: this (rcx) homed to r11, indirect call through [r11+8],
// and the remaining args re-shuffled for the callee:
//   rcx = rdx (context), rdx = (u8)r8, r8 = (u8)r9
// then al = 1 and return.  That is a function-pointer member at +8
// (not a vtable call: no load of [rcx] first), invoked with three args.

typedef bool (*DispatchFn)(void* context, unsigned char first, unsigned char second);

struct Dispatcher {
    void*        unknown;   // +0x0
    DispatchFn   fn;        // +0x8
};

bool Dispatch(Dispatcher* self, void* context, unsigned char first, unsigned char second) {
    self->fn(context, first, second);
    return true;
}
