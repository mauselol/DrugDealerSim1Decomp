// src: reasoned from original.asm 0x1404d6f50
// Original size: 51 bytes
// Flags: /O2 /GS-

// Virtual method at vtable offset 0x20 (slot 4) returns bool
class IVTable0xC0 {
public:
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual bool CheckCondition() = 0;  // slot 4, offset 0x20
};

// src: original.asm shows:
// rcx = this (some class with interface at offset 0xC0)
// rdx = unused (2nd param)
// r8 = pValueOnTrue (3rd param, void*)
// r9 = ppOutput (4th param, void**)
// Calls [this+0xC0]->vtable[4]()
// If returns true (al != 0), *ppOutput = pValueOnTrue; else *ppOutput = 0
extern "C" void SetOutputFromCondition(void* thisPtr, void* unused, void* pValueOnTrue, void** ppOutput) {
    // src: mov rcx, [rcx+0xC0] - load interface pointer at offset 0xC0
    // Q4: raw offset access on unknown type (not in shared headers) - FLAG debt
    IVTable0xC0* pInterface = *reinterpret_cast<IVTable0xC0**>(reinterpret_cast<char*>(thisPtr) + 0xC0);
    
    // src: mov rax, [rcx]; call [rax+0x20] - virtual call slot 4
    bool result = pInterface->CheckCondition();
    
    // src: xor ecx,ecx; test al,al; cmovne rcx,rbx
    // If result is true, use pValueOnTrue (r8), else nullptr
    void* outputValue = result ? pValueOnTrue : nullptr;
    
    // src: mov [rdi], rcx - store to *ppOutput (rdi = r9)
    *ppOutput = outputValue;
}
