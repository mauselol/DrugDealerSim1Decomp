// src: reasoned 0x140737850 original.asm (Capstone disassembly of original.bin)
// Evidence: 40 53 | 48 83 ec 20 | 48 8b d9 | 48 8b 89 68 03 00 00 | 48 85 c9 | 74 0a
//           | 48 8b 01 | ba 01 00 00 00 | ff 10 | 48 c7 83 68 03 00 00 00 00 00 00
//           | 48 83 c4 20 | 5b | c3
// Shape:    push rbx; sub rsp,0x20; mov rbx,rcx; mov rcx,[rcx+0x368]; test rcx,rcx; je;
//           mov rax,[rcx]; mov edx,1; call [rax] (vtable slot 0, arg=1 in edx);
//           mov [rbx+0x368],0; add rsp,0x20; pop rbx; ret
#include <cstdint>

// Ghidra signature `void NotifyAndClear()` misses the `this` param - trust original.asm (rcx = this).
// Flag at offset 0x368 is a qword pointer to an interface; slot 0 is called with int arg 1,
// then the field is nulled. Pack: /O2 /GS- (v141).
struct Iface368 {
    virtual void VFunc0(int32_t Value) = 0;   // vtable slot 0, called via call [rax+0]
};

struct Owner {
    char Pad368[0x368];     // Field368 lands at offset 0x368 (0x368 % 8 == 0)
    Iface368* Field368;     // +0x368, nulled after the dispatch
};

// src: reasoned 0x140737850 — null-check, virtual-call slot 0 with arg 1, then clear field.
void NotifyAndClear(Owner* self) {
    if (auto* p = self->Field368) {
        p->VFunc0(1);
    }
    self->Field368 = nullptr;
}
