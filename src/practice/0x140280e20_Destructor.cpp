// Reconstructed from 0x140280e20 (61 bytes)
#include <cstdint>
// Original asm:
//   push rbx
//   sub rsp, 0x20
//   mov rbx, [rdx+8]
//   test rbx, rbx
//   je L_exit
//   sub dword [rbx+8], 1
//   jne L_exit
//   mov rax, [rbx]
//   mov rcx, rbx
//   call qword [rax]          // vtable[0] - destructor
//   sub dword [rbx+0xc], 1
//   jne L_exit
//   mov rax, [rbx]
//   mov edx, 1
//   mov rcx, rbx
//   add rsp, 0x20
//   pop rbx
//   jmp qword [rax+8]        // vtable[1] - deleting destructor (TAIL CALL)
// L_exit:
//   add rsp, 0x20
//   pop rbx
//   ret

// Param2 (rdx) layout:
//   +0x08: RefCountedObject* (rbx)
// RefCountedObject layout:
//   +0x00: vtable*
//   +0x08: RefCount1 (dword, decremented first)
//   +0x0c: RefCount2 (dword, decremented second)
//   vtable[0]: destructor(void* This)
//   vtable[1]: deleting_destructor(void* This, uint32_t flags)
// Stack frame: push rbx + sub rsp, 0x20 (shadow space, 16-byte aligned)

struct RefCountedObject {
    virtual void Destructor() = 0;                    // vtable[0] at +0x00
    virtual void DeletingDestructor(int32_t flags) = 0; // vtable[1] at +0x08
    // Q4: VTable offsets 0 and 8
    
    int32_t RefCount1;  // +0x08
    int32_t RefCount2;  // +0x0c
    // Q4: Named fields at real offsets
};

struct Param2Type {
    char Pad[8];              // +0x00-0x07
    RefCountedObject* Object; // +0x08
    // Q4: Named fields at real offsets
};

// Q14: Tail call via return statement matches original's jmp after stack cleanup
// src: reasoned - dual refcounts at +8/+0xc, vtable[0] then tail-call vtable[1] with flags=1
void ReleaseRefCount(void* This, Param2Type* Param2) {
    (void)This; // Q5: This unused in this function (original doesn't use rcx after entry)
    
    RefCountedObject* obj = Param2->Object; // mov rbx, [rdx+8]
    if (obj == nullptr) {                   // test rbx, rbx; je L_exit
        return;
    }
    
    obj->RefCount1 -= 1;                    // sub [rbx+8], 1
    if (obj->RefCount1 != 0) {              // jne L_exit
        return;
    }
    
    obj->Destructor();                      // mov rax, [rbx]; mov rcx, rbx; call [rax]
    
    obj->RefCount2 -= 1;                    // sub [rbx+0xc], 1
    if (obj->RefCount2 != 0) {              // jne L_exit
        return;
    }
    
    // Q14: Tail call - return + call in one statement matches jmp after stack cleanup
    // Original: add rsp, 0x20; pop rbx; jmp [rax+8] with edx=1
    return obj->DeletingDestructor(1);      // mov edx, 1; mov rcx, rbx; jmp [rax+8]
}
