// src: reasoned 0x140f05e80
// Original size: 34 bytes
// Flags: /O2 /GS-
//
// Disassembly shape:
//   push rbx; sub rsp,0x20
//   mov rax,[rcx]; mov rbx,rdx; call qword ptr [rax+0x110]   ; virtual slot 34
//   mov eax,[rbx+4]; not eax; xor eax,[rbx+8]; xor eax,[rbx]
//   add rsp,0x20; pop rbx; ret
//
// So: a call through vtable entry 34 (+0x110) on `Self`, then a 3-dword
// hash of `Other`: ~Other.Field04 ^ Other.Field08 ^ Other.Field00.

struct FHashView;

// Vtable skeleton: one virtual per slot; the call targets slot 34 (+0x110).
struct IHashSource {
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
    virtual void Slot34(FHashView* Other);
};

struct FHashView {
    unsigned int Field00;
    unsigned int Field04;
    unsigned int Field08;
};

int HashCombine(IHashSource* Self, FHashView* Other) {
    Self->Slot34(Other);
    return ~Other->Field04 ^ Other->Field08 ^ Other->Field00;
}
