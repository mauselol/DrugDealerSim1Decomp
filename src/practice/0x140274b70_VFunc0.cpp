// Reconstructed from 0x140274b70 (47 bytes)
// Original asm:
//   sub rsp, 0x28
//   cmp qword [rcx+8], 0
//   je L_false
//   mov rcx, [rcx+0x98]
//   test rcx, rcx
//   je L_false
//   mov rax, [rcx]
//   call qword [rax+0x20]
//   test al, al
//   je L_false
//   mov al, 1
//   add rsp, 0x28; ret
// L_false:
//   xor al, al
//   add rsp, 0x28; ret

// Class layout (This):
//   +0x00: vtable*
//   +0x08: Field8 (ptr, null check)
//   +0x98: Field98 (ptr to object with vtable, null check, then vcall)
// VTable at Field98: target at offset 0x20 (4th entry, index 4) -> returns bool (al)
// Stack frame: 0x28 bytes (0x20 shadow + 0x8 alignment for 16-byte stack before call)

struct Field98Type {
    virtual void VFunc0() = 0;           // vtable[0] at +0x00
    virtual void VFunc1() = 0;           // vtable[1] at +0x08
    virtual void VFunc2() = 0;           // vtable[2] at +0x10
    virtual void VFunc3() = 0;           // vtable[3] at +0x18
    virtual unsigned char VirtualMethod4() = 0; // vtable[4] at +0x20, returns bool
    // Q4: VTable offset 0x20 = index 4
};

struct ThisType {
    void* VTable;           // +0x00
    void* Field8;           // +0x08
    char Pad[0x88];         // +0x10 to +0x97 (0x98 - 0x10 = 0x88 bytes)
    Field98Type* Field98;   // +0x98
    // Q4: Named fields at real offsets
};

// Q14: Early returns match original's branch structure (je to common false exit)
// src: reasoned - null checks at +8 and +0x98, vcall at [Field98]->vtable[4], bool return
unsigned char CheckAndCall(void* This) {
    // Stack alignment: sub rsp, 0x28 (16-byte aligned for call)
    ThisType* self = static_cast<ThisType*>(This);
    
    if (self->Field8 == nullptr) {           // cmp [rcx+8], 0; je L_false
        return 0;                            // xor al, al; add rsp, 0x28; ret
    }
    
    Field98Type* obj = self->Field98;        // mov rcx, [rcx+0x98]
    if (obj == nullptr) {                    // test rcx, rcx; je L_false
        return 0;                            // xor al, al; add rsp, 0x28; ret
    }
    
    // mov rax, [rcx]; call qword [rax+0x20]
    unsigned char result = obj->VirtualMethod4(); // returns bool in al
    if (result == 0) {                       // test al, al; je L_false
        return 0;                            // xor al, al; add rsp, 0x28; ret
    }
    
    return 1;                                // mov al, 1; add rsp, 0x28; ret
}
