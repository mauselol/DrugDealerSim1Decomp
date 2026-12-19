// 0x140273a40 - 73 bytes - member function
// src: reasoned from original.asm

#define V(n) virtual void v##n() {}

struct IRefCounted {  // refcounted object at arg2+8
    virtual void Release();  // slot 0 at offset 0 (matches call [rax])
    virtual void Cleanup(int flag);  // slot 1 at offset 8
    int RefCount1;  // offset 8 (after vptr)
    int RefCount2;  // offset 0xc
};

struct IOuter {  // type of arg2 (rdx)
    void* VTable;
    IRefCounted* Inner;  // offset 0x8
};

struct FView {  // 'this' in rcx
    void* VTable;
    // 94 dummy virtuals to reach slot 94 at offset 0x2f0
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9)
    V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19)
    V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29)
    V(30) V(31) V(32) V(33) V(34) V(35) V(36) V(37) V(38) V(39)
    V(40) V(41) V(42) V(43) V(44) V(45) V(46) V(47) V(48) V(49)
    V(50) V(51) V(52) V(53) V(54) V(55) V(56) V(57) V(58) V(59)
    V(60) V(61) V(62) V(63) V(64) V(65) V(66) V(67) V(68) V(69)
    V(70) V(71) V(72) V(73) V(74) V(75) V(76) V(77) V(78) V(79)
    V(80) V(81) V(82) V(83) V(84) V(85) V(86) V(87) V(88) V(89)
    V(90) V(91) V(92) V(93)  // slots 0-93
    virtual void Slot94(IOuter* arg);  // slot 94 at offset 0x2f0
    void DispatchAndRelease(IOuter* arg2);  // src: member function at 0x140273a40
};

void FView::DispatchAndRelease(IOuter* arg2) {  // src: rcx=this, rdx=arg2
    this->Slot94(arg2);  // src: call [rax+0x2f0] at 0x140273a4c

    IRefCounted* inner = arg2->Inner;  // src: mov rbx, [rbx+8] at 0x140273a52
    if (inner == nullptr)  // src: test rbx,rbx / je at 0x140273a59
        return;

    if (--inner->RefCount1 != 0)  // src: sub dword [rbx+8],1 / jne at 0x140273a5f
        return;

    inner->Release();  // src: call [rax] at 0x140273a67 (slot 0)

    if (--inner->RefCount2 != 0)  // src: sub dword [rbx+0xc],1 / jne at 0x140273a6d
        return;

    inner->Cleanup(1);  // src: jmp [rax+8] at 0x140273a7f (tail call slot 1, edx=1)
}
