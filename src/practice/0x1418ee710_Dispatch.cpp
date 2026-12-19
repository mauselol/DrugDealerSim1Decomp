// Function: Job::Dispatch  VA: 0x1418ee710  size: 34  class: Job
// src: reasoned - original.asm loads this->vtable (mov rax,[rcx]) and calls slot 8
// (call [rax+0x40]); rdx/r8/r9 are forwarded untouched, and a zeroed 8-byte local
// is passed by address as the 5th argument (mov [rsp+0x40],0; lea r10,[rsp+0x40];
// mov [rsp+0x20],r10). Ghidra's "void FUN_1418ee710()" prototype missed the
// forwarded register parameters (Q3/Q9: none kept - register reads in original.asm win).
// Q14: vtable slots 0..7 are skeleton-only declarations so Submit lands in slot 8
// (0x40/8); slot 0 in the real class is whatever precedes it, never called here.
// Evidence: call+ret (no tail jump) because &Result escapes into the incoming
// home area; MSVC v141 /O2 places the never-read local in the caller-provided
// home slot rcx (pattern: library/patterns/handoff-slice-28-notes.md, 0x141dad1e0).

#define V(n) virtual void v##n();

struct Job {
    V(0) V(1) V(2) V(3)
    V(4) V(5) V(6) V(7)
    virtual void Submit(void* a, void* b, void* c, void** OutResult);
    void Dispatch(void* a, void* b, void* c);
};

void Job::Dispatch(void* a, void* b, void* c) {
    void* Result = nullptr;
    Submit(a, b, c, &Result);
}
