// src: reasoned
// Reconstructed from original.asm (17 bytes):
//   sub rsp, 0x28
//   mov rax, qword ptr [rcx]     ; rcx = this/object pointer; load vtable pointer
//   xor edx, edx                 ; second argument = 0
//   call qword ptr [rax + 0x48]  ; vtable slot index 9 (9 * 8 = 0x48); this in rcx
//   add rsp, 0x28
//   ret
//
// rcx is the object ("this") pointer even though Ghidra's signature records no
// parameter: [rcx] is dereferenced as the vtable. The vtable entry invoked is
// slot9 at offset 0x48, called as slot9(self, 0). VTable/Obj are pure layout
// types, so no extra code is emitted beyond this function.
//
// Q14: the trailing empty labelled statement keeps the call frame (call + ret)
//     instead of letting /O2 collapse the tail call to a `jmp [rax + 0x48]`,
//     matching the original's framed call exactly.
struct VTable {
    void (*slot0)(void*);
    void (*slot1)(void*);
    void (*slot2)(void*);
    void (*slot3)(void*);
    void (*slot4)(void*);
    void (*slot5)(void*);
    void (*slot6)(void*);
    void (*slot7)(void*);
    void (*slot8)(void*);
    void (*slot9)(void*, int);   // vtable offset 9 * 8 = 0x48
};
struct Obj {
    VTable* vt;
};
void CallVTableSlot9(Obj* self) {
    self->vt->slot9(self, 0);
exit_label:
    ;
}
