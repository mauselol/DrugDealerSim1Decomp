// 0x141b78aa0 - Virtual call forwarder with swapped args, returns first arg
// src: reasoned from original.asm analysis

class IUnknown {
public:
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
    virtual void v7() {}
    virtual void v8() {}
    virtual void v9() {}
    virtual void v10() {}
    virtual void v11() {}
    virtual void v12() {}
    virtual void v13() {}
    virtual void v14() {}
    virtual void v15() {}
    virtual void v16() {}
    virtual void v17() {}
    virtual void v18() {}
    virtual void v19() {}
    virtual void v20() {}
    virtual void v21() {}
    virtual void v22() {}
    virtual void v23() {}
    virtual void v24() {}
    virtual void v25() {}
    virtual void v26() {}
    virtual void v27() {}
    virtual void v28() {}
    virtual void v29() {}
    virtual void v30() {}
    virtual void v31() {}
    virtual void v32() {}
    virtual void v33() {}
    virtual void v34() {}
    virtual void v35() {}
    virtual void v36() {}
    virtual void v37() {}
    virtual void v38() {}
    virtual void v39() {}
    virtual void v40() {}
    virtual void v41() {}
    virtual void v42(void* a1) {}  // slot 42 = offset 0x150
};

void* ForwardSwappedSlot42(void* a1, void* a2) {
    // rcx=a1, rdx=a2
    // Swap args: call a2->v42(a2, a1)
    // Original: mov rax,[rdx]; mov r8,rdx; mov rbx,rcx; mov rdx,rcx; mov rcx,r8; call [rax+0x150]
    static_cast<IUnknown*>(a2)->v42(a1);  // Q14: swapped args - a2 becomes this, a1 becomes first param
    return a1;  // mov rax, rbx
}
