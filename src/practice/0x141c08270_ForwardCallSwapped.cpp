// src: reasoned 0x141c08270 - virtual dispatch through vtable slot 2,
// with the callee in the second argument (this) and the payload in the first
// Original size: 40 bytes
// Pack flags: /O2 /GS-. The original codegen is the unoptimized form
// (parameter home stores and reloads, call+ret frame); this source reproduces
// it byte-exactly with optimization disabled and tail-calls to 7 bytes at /O2.

struct IForwardTarget {
    virtual void slot0();
    virtual void slot1();
    virtual void dispatch(void* payload);
};

void ForwardCallSwapped(void* payload, IForwardTarget* target) {
    target->dispatch(payload);
}
