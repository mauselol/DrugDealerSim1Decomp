// src: reasoned 0x141c06d90 - virtual dispatch through vtable slot 3
// Original size: 40 bytes
// Pack flags: /O2 /GS-. The original codegen is the unoptimized form
// (parameter home stores and reloads, call+ret frame); this source reproduces
// it byte-exactly with optimization disabled and tail-calls to 7 bytes at /O2.

struct IForwardTarget {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void dispatch(void* payload);
};

void ForwardCall(IForwardTarget* target, void* payload) {
    target->dispatch(payload);
}
