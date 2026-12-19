// src: reasoned from original.asm
// Original size: 52 bytes
// Flags: /Od /GS- (unoptimized - home stores, redundant loads)
// Assembly: this+0x10 -> m_ptr -> vptr -> call [vptr+0x38](m_ptr); return 1

#define V(n) virtual void v##n() {}
struct Inner { V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) };

struct Outer {
    long long _pad0;  // 0x00
    long long _pad1;  // 0x08
    Inner* m_ptr;     // 0x10
};

// Free function matching the original address
bool InvokeInnerSlot7(Outer* self) {
    // Match original: take address of m_ptr to force add rax,0x10 + store/reload
    Inner** pp = &self->m_ptr;
    // Virtual call: vptr in rax, m_ptr in rcx
    (*pp)->v7();
    return true;
}

// Q14: Taking address of m_ptr forces compiler to compute this+0x10 explicitly
// (add rax,0x10) and store/reload it, matching original's redundant loads.
