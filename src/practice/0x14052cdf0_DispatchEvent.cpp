// src: reasoned from original.asm (three indirect dispatches; no symbol/xref evidence)
// 0x14052cdf0 - 53 bytes - flags /O2 /GS-
//
// this(rcx) is saved to rbx across two calls; field 0 is re-read for the tail
// call. Field 0's slot 5 (0x28) returns a result object; its slot 7 (0x38) is
// called with no arguments (cl141 loads the vtable into rdx as scratch, so
// rdx = [result] at the call). Non-null return -> function returns; null ->
// field 0's slot 2 (0x10) is tail-called after the epilogue.
//
// Byte MATCH at /O2 /GS-. Note: the two-argument fnptr reading of the second
// dispatch (`mov rdx,[rax]; call [rdx+0x38]`) is a dead end under cl 19.16 -
// it forces an r8 detour (mov r8,[rax]; mov rdx,r8; call [r8+0x38]); the
// no-arg virtual-call model reproduces the original exactly.

// dtor + q0..q5 occupy slots 0-6 so Resolve lands on slot 7 (0x38),
// matching the original's `call [rdx+0x38]` (verified by probe compile).
struct QueryResult {
    virtual ~QueryResult();
    virtual void q0();
    virtual void q1();
    virtual void q2();
    virtual void q3();
    virtual void q4();
    virtual void q5();
    virtual void* Resolve();           // slot 7 -> 0x38
};

struct Handler {
    virtual void v0();                     // 0x00
    virtual void v1();                     // 0x08
    virtual void RunDefault();             // 0x10 slot 2
    virtual void v3();                     // 0x18
    virtual void v4();                     // 0x20
    virtual QueryResult* FindResult();     // 0x28 slot 5
};

struct Dispatcher {
    Handler* Handler;          // 0x00
};

void DispatchEvent(Dispatcher* self) {
    Handler* handler = self->Handler;
    QueryResult* result = handler->FindResult();
    void* resolved = result->Resolve();
    if (resolved != nullptr)
        return;
    self->Handler->RunDefault();
}
