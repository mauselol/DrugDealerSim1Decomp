// Function: Pool::Clear  VA: 0x1419112b0  size: 37  class: Pool
// src: reasoned - original.asm does a virtual call on slot 1 (mov rax,[rcx];
// call [rax+8]) with arg2 = 0x20 in edx (int-sized), then zeroes 32 bytes through
// the returned pointer in rax (xor ecx,ecx; mov [rax+N],rcx for N=0,8,0x10,0x18).
// Ghidra's "void FUN_1419112b0()" prototype missed the this-call (register reads
// in original.asm win; no Q3/Q9 placeholders kept).
// Q14: vtable slot 0 is a skeleton declaration so Acquire lands in slot 1 (0x8/8);
// Buffer's four qword fields are shape-required (any 32-byte POD zero gives the
// same 4 register stores - memset(b,0,32) compiles byte-identically, verified).
// Field-by-field zeroing and memset both MATCH; named-field form kept for readability.

struct Buffer {
    unsigned __int64 Head;
    unsigned __int64 Tail;
    unsigned __int64 Capacity;
    unsigned __int64 Flags;
};

struct Pool {
    virtual void v0();
    virtual Buffer* Acquire(int Size);
    void Clear();
};

void Pool::Clear() {
    Buffer* b = Acquire(0x20);
    b->Head = 0;
    b->Tail = 0;
    b->Capacity = 0;
    b->Flags = 0;
}
