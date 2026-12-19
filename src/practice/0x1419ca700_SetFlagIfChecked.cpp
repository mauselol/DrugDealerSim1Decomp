// src: ghidra 0x1419ca700 + reasoned from original.asm
// Original size: 39 bytes
// Flags: /O2 /GS-
// Q14: adjust this by +0xF0 to reach subobject, call vtable slot 5, conditionally set flag at +0x148

// Minimal vtable for subobject at offset +0xF0
struct SubobjectVTable {
#define V(n) void* v##n;
    V(0) V(1) V(2) V(3) V(4)
    unsigned char (*CheckFunc)(void*); // slot 5, returns byte/bool in al
#undef V
};

struct Subobject {
    SubobjectVTable* vptr;
};

struct MainObject {
    char gap_F0[0xF0];      // src: reasoned from add rcx, 0xF0
    Subobject sub;          // src: subobject at offset 0xF0
    char gap_148[0x148 - 0xF0 - sizeof(Subobject)]; // src: padding to flag offset
    unsigned int flags;     // src: or dword ptr [rbx+0x148], 1
    // ... other fields
};

// src: original.asm - push rbx; sub rsp,20h; mov rbx,rcx; add rcx,0F0h; mov rax,[rcx]; call [rax+28h]; test al,al; je end; or dword ptr [rbx+148h],1; end: add rsp,20h; pop rbx; ret
void SetFlagIfChecked(MainObject* thisptr) {
    Subobject* sub = &thisptr->sub; // src: add rcx, 0xF0
    if (sub->vptr->CheckFunc(sub)) { // src: call [rax+0x28]; test al,al; je
        thisptr->flags |= 1u; // src: or dword ptr [rbx+0x148], 1
    }
}
