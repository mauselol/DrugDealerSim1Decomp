// src: reasoned - null-guarded virtual call (slot +0x48) then int field +0x28
// Original: 33 bytes, /O2 /GS-.
// Shape: sub rsp,0x28; test rdx,rdx; jne body; xor eax,eax; add rsp,0x28; ret;
//        body: mov rax,[rdx]; mov rcx,rdx; call [rax+0x48]; mov eax,[rax+0x28]; ...
// rcx (first argument) is never touched, the queried object arrives in rdx.

struct FInner
{
    long long Field00;   // +0x00
    long long Field08;   // +0x08
    long long Field10;   // +0x10
    long long Field18;   // +0x18
    long long Field20;   // +0x20
    int       Value;     // +0x28
};

struct FOuter
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual FInner* GetInner();   // slot 9 -> vtable +0x48
};

int GetInnerValue(void* Context, FOuter* Outer)
{
    if (Outer == nullptr)
        return 0;
    return Outer->GetInner()->Value;
}
