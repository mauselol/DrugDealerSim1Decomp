// src: reasoned 0x140565f30 - OR of four int32 flags acts as a "has value"
// test: when all four are zero the embedded subobject at +0x10 is treated as
// absent and the 16-byte output is zeroed; otherwise its vtable slot-3 method
// is invoked. The second argument is returned on every path.
// Evidence (original.asm): 'or eax,[rcx]' chain (0xc,8,4,0) feeding
// 'lea rcx,[rcx+0x10]; mov eax,0; cmove rcx,rax'; 'call [rax+0x18]';
// zero path 'mov [rdx],rax; mov [rdx+8],rax'. Ternary spelled
// "acc != 0 ? sub : null" so v141 emits cmove (not cmovne) and keeps rdx live.

#include <cstdint>

// Slot 3 (vtable offset 0x18) is the invoked method; slots 0-2 only position
// it there. Declared, never defined, so no skeleton code lands in .text.
struct Sub {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};

struct FWidget {
    int32_t Flag0; // +0x00
    int32_t Flag4; // +0x04
    int32_t Flag8; // +0x08
    int32_t FlagC; // +0x0c
    Sub Sub10;     // +0x10
};

void** Resolve(FWidget* self, void** ppOut) {
    int32_t acc = self->Flag0 | self->Flag4 | self->Flag8 | self->FlagC;
    Sub* p = acc != 0 ? &self->Sub10 : nullptr;
    if (p != nullptr) {
        p->v3();
        return ppOut;
    }
    ppOut[0] = nullptr;
    ppOut[1] = nullptr;
    return ppOut;
}