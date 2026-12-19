// src: reasoned 0x1413bbe30 original.asm
// Shape: virtual dispatch through vtable slot 0x28 returning a child object pointer;
// when non-null, bit 5 of a 32-bit flag word at +0x7e8 is returned, otherwise 0.

struct FChild {
    unsigned char Unknown[0x7e8];
    unsigned int Flags;  // +0x7e8
};

// Interface skeleton: one virtual per vtable slot so GetChild lands at +0x140.
class IHasChild {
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
    virtual FChild* GetChild();  // vtable +0x140
};

int GetChildFlag5(IHasChild* Self) {
    FChild* Child = Self->GetChild();
    if (Child)
        return (Child->Flags >> 5) & 1;
    return 0;
}
