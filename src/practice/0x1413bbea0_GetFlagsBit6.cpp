// src: reasoned 0x1413bbea0
// Original size: 40 bytes, flags /O2 /GS-
// sub rsp,0x28 ; mov rax,[rcx] ; call [rax+0x140] ; test rax,rax ; je epilogue
// mov eax,[rax+0x7e8] ; shr eax,6 ; and eax,1 ; epilogue: add rsp,0x28 ; ret
// call [rax+0x140] = virtual slot 40 (0x140/8), returns child; bit-6 of flags at +0x7e8

struct FChildObject {
    unsigned char m_reserved[0x7e8];
    unsigned int m_flags;
};

struct IChildSource {
    #define V(n) virtual void v##n() {}
    V(0)V(1)V(2)V(3)V(4)V(5)V(6)V(7)V(8)V(9)V(10)V(11)V(12)V(13)V(14)V(15)
    V(16)V(17)V(18)V(19)V(20)V(21)V(22)V(23)V(24)V(25)V(26)V(27)V(28)V(29)V(30)V(31)
    V(32)V(33)V(34)V(35)V(36)V(37)V(38)V(39)
    virtual FChildObject* GetChild();
};

int GetFlagsBit6(IChildSource* self) {
    FChildObject* o = self->GetChild();
    if (o != nullptr) {
        return (o->m_flags >> 6) & 1u;
    }
    return 0;
}
