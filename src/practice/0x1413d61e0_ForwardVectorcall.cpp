// src: reasoned  virtual-call forwarder (36 bytes, /O2 /GS-)
//
// this->m_Child (offset 0x20) is asked to invoke its vtable slot at byte
// offset 0x260 (= slot 76), forwarding this plus the incoming arguments.
// Evidence from the original code:
//   mov rdx, rcx                     -> this is forwarded as the 2nd argument
//   mov dword ptr [rsp + 0x20], r9d   -> the int argument goes on the stack
//   mov rcx, qword ptr [rcx + 0x20]   -> callee object is this->m_Child
//   mov r9, r8                       -> the pointer argument is forwarded
//   movaps xmm2, xmm1                -> the __m128 argument is forwarded
//   call qword ptr [rax + 0x260]      -> vtable slot 0x4c
//
// The __m128 argument is passed by value in xmm1/xmm2, which on this toolchain
// requires __vectorcall (the default x64 convention passes __m128 by
// reference).

#include <immintrin.h>

struct Child {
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
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void __vectorcall Invoke(void* self, __m128 value, void* context, int flags);
};

struct Wrapper {
    void* m_Unk00;
    void* m_Unk08;
    void* m_Unk10;
    void* m_Unk18;
    Child* m_Child;  // 0x20
    void __vectorcall Forward(__m128 value, void* context, int flags);
};

void __vectorcall Wrapper::Forward(__m128 value, void* context, int flags) {
    m_Child->Invoke(this, value, context, flags);
}
