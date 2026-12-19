// Reconstructed from 0x1411dc800 (39 bytes)
// src: reasoned from original.asm

// Class with virtual function at slot 15 (offset 0x78)
// Fields at specific offsets matching original
class FStateHolder {
public:
    // vtable pointer at offset 0x00 (implicit)
    // 14 dummy virtual functions to push target to slot 15 (offset 0x78)
    virtual void Virt0() = 0;
    virtual void Virt1() = 0;
    virtual void Virt2() = 0;
    virtual void Virt3() = 0;
    virtual void Virt4() = 0;
    virtual void Virt5() = 0;
    virtual void Virt6() = 0;
    virtual void Virt7() = 0;
    virtual void Virt8() = 0;
    virtual void Virt9() = 0;
    virtual void Virt10() = 0;
    virtual void Virt11() = 0;
    virtual void Virt12() = 0;
    virtual void Virt13() = 0;
    virtual void Virt14() = 0;
    virtual void VirtualFunc15() = 0;  // slot 15, offset 0x78

    // Padding to match field offsets
    char pad_08[0x44 - 0x08];  // 0x08 to 0x44
    int m_primary;  // offset 0x44
    char pad_48[0x4c - 0x48];  // 0x48 to 0x4c (4 bytes)
    int m_secondary;  // offset 0x4c
    char pad_50[0x54 - 0x50];  // 0x50 to 0x54 (4 bytes)
    unsigned char m_state;  // offset 0x54
};

// Wrapper function matching the assembly:
// push rbx
// sub rsp, 0x20
// mov rax, [rcx]           ; load vtable
// mov rbx, rcx             ; save this
// call [rax+0x78]          ; virtual call at slot 15
// mov [rbx+0x44], -2       ; m_primary = -2
// mov [rbx+0x4c], -2       ; m_secondary = -2
// mov [rbx+0x54], 0        ; m_state = 0
// add rsp, 0x20
// pop rbx
// ret
void NotifyAndReset(FStateHolder* thisptr) {
    // Q14: Save this to rbx across virtual call, then reset fields to sentinel values (-2, -2, 0)
    // Q4: Field offsets matched exactly from original asm (0x44, 0x4c, 0x54)
    // Q14: 14 dummy virtuals force target to slot 15 (offset 0x78) for call [rax+0x78]
    thisptr->VirtualFunc15();
    thisptr->m_primary = -2;
    thisptr->m_secondary = -2;
    thisptr->m_state = 0;
}
