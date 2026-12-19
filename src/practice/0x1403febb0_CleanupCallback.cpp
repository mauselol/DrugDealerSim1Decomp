// 0x1403febb0 - 43 bytes
// src: reasoned from original.asm analysis

#define V(n) virtual void v##n() {}

struct ICallback { // src: reasoned - vtable target at [rcx+0x50] has virtual at slot 5
    V(0) V(1) V(2) V(3) V(4)
    virtual void Release(int flag) = 0; // slot 5 (0x28), src: call [rax+0x28] with edx=1
};

struct FContext { // src: reasoned - this pointer layout
    void* VTable;          // +0x00
    char pad_008[0x48];    // +0x08..0x4F
    ICallback* Callback;   // +0x50, src: mov rcx,[rcx+0x50]; test; je; call v5(1); mov [rbx+0x50],0

    void CleanupCallback(); // src: reasoned from original.asm
};

void FContext::CleanupCallback() { // src: reasoned from original.asm - push rbx; sub rsp,0x20; mov rbx,rcx...
    if (Callback != nullptr) { // src: test rcx,rcx; je skip
        Callback->Release(1);  // src: mov rax,[rcx]; mov edx,1; call [rax+0x28]
    }
    Callback = nullptr;        // src: mov qword ptr [rbx+0x50],0
}
