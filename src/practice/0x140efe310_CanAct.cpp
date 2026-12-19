// src: reasoned 0x140efe310
// Original size: 36 bytes
// Flags: /O2 /GS-
//
// Disassembly shape:
//   sub rsp,0x28
//   mov eax,[rcx+0xb0]; shr eax,1; test al,1; je call_path
//   xor al,al; add rsp,0x28; ret                  ; return false
// call_path:
//   mov rax,[rcx]; call qword ptr [rax+0x68]      ; virtual slot 13
//   mov al,1; add rsp,0x28; ret                   ; return true

// Vtable skeleton: one virtual per slot; the call targets slot 13 (+0x68).
class CAbilityOwner {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();

private:
    char m_pad[0xa8];        // vptr (+0x00) .. +0xb0
    unsigned int m_flags;    // +0xb0

public:
    bool CanAct();
};

bool CAbilityOwner::CanAct() {
    bool bBlocked = (m_flags >> 1) & 1;
    if (bBlocked)
        return false;
    Slot13();
    return true;
}
