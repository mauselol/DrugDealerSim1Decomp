// src: reasoned from the original disassembly - forwards the second argument
// to a virtual slot on a sub-object stored at +0x748, then returns it.
// Original size: 34 bytes. Flags: /O2 /GS-.

struct IDispatchTarget {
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
    virtual void Slot23(void* Argument);
};

struct FUnknownPrefix {
    unsigned char Bytes[0x748];
};

struct FDispatcherOwner {
    FUnknownPrefix Prefix;
    IDispatchTarget* Dispatcher;
    void* Dispatch(void* Argument);
};

void* FDispatcherOwner::Dispatch(void* Argument) {
    Dispatcher->Slot23(Argument);
    return Argument;
}
