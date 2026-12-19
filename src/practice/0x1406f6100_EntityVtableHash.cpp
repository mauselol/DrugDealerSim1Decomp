// src: reasoned (original.asm 0x1406f6100: virtual call via [vtable+0x110] on first arg,
//        then signed fold of second arg's vptr: (s64)vptr >> 32, * 0x17, + (vptr & 0xffffffff), result in eax)
// Q14: vtable slot 0x22 modeled as the 35th virtual member; sar requires signed vptr; vptr read via cast (MSVC)
struct GameEntity {
    virtual void VSlot00() = 0;
    virtual void VSlot01() = 0;
    virtual void VSlot02() = 0;
    virtual void VSlot03() = 0;
    virtual void VSlot04() = 0;
    virtual void VSlot05() = 0;
    virtual void VSlot06() = 0;
    virtual void VSlot07() = 0;
    virtual void VSlot08() = 0;
    virtual void VSlot09() = 0;
    virtual void VSlot10() = 0;
    virtual void VSlot11() = 0;
    virtual void VSlot12() = 0;
    virtual void VSlot13() = 0;
    virtual void VSlot14() = 0;
    virtual void VSlot15() = 0;
    virtual void VSlot16() = 0;
    virtual void VSlot17() = 0;
    virtual void VSlot18() = 0;
    virtual void VSlot19() = 0;
    virtual void VSlot20() = 0;
    virtual void VSlot21() = 0;
    virtual void VSlot22() = 0;
    virtual void VSlot23() = 0;
    virtual void VSlot24() = 0;
    virtual void VSlot25() = 0;
    virtual void VSlot26() = 0;
    virtual void VSlot27() = 0;
    virtual void VSlot28() = 0;
    virtual void VSlot29() = 0;
    virtual void VSlot30() = 0;
    virtual void VSlot31() = 0;
    virtual void VSlot32() = 0;
    virtual void VSlot33() = 0;
    virtual void VSlot34() = 0;   // vtable offset 0x110 (index 0x22)
};

int EntityVtableHash(GameEntity* entity, GameEntity* other) {
    entity->VSlot34();                                   // call qword ptr [rax + 0x110]
    __int64 vptr = *(__int64*)other;                     // mov rcx, [rbx]  (read other's vptr)
    int hi = (int)(vptr >> 32);                          // sar rax, 0x20  (arithmetic shift on signed)
    hi = hi * 0x17;                                      // imul eax, eax, 0x17
    return hi + (int)vptr;                               // add eax, ecx
}
