// src: reasoned (original.asm)
// Function 0x141593210, size 35, flags /O2 /GS-. Ghidra signature "void()" misses the
// 'this' param (rcx is read). Real shape: void Clear(Outer* this).
//
// Disassembly:
//   mov rbx, rcx            ; save this
//   mov rcx, [rcx]          ; rcx = this->m_target  (first field is a pointer)
//   test rcx, rcx / je skip ; null check
//   mov rax, [rcx]          ; rax = m_target->vftable[0]
//   call [rax]              ; virtual slot-0 call on m_target
// skip:
//   mov [rbx], 0            ; this->m_target = nullptr
//
// slot 0 of a vtable with a leading virtual destructor is the destructor; a plain
// method avoids the destructor's push-rbx spill, so model slot 0 as a normal virtual.

struct Target {
#define V(n) virtual void v##n() {}
V(0)
#undef V
};

struct Outer {
    Target* m_target;   // offset 0, named field (not raw offset) — Q4
};

void Clear(Outer* self) {   // named param (self; 'this' is reserved) — Q3/Q9 clean
    if (self->m_target != nullptr) {  // if (p != nullptr) shape -> je polarity; nulling inside if -> je disp 0x0c
        self->m_target->v0();
        self->m_target = nullptr;     // only null on the non-null path (matches original je target)
    }
}
