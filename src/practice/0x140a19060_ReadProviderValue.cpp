// src: reasoned from the disassembly - virtual dispatch at vtable slot 9
// followed by a 32-bit field read at +0x90, guarded by a null check.

// View of the object returned by the virtual call: the only field this
// function reads is the 32-bit value at +0x90.
struct FValueView {
    unsigned char Unknown00[0x90];  // leading storage this function never touches
    int Value;                      // +0x90
};

// Interface with one virtual entry per vtable slot up to the one used here.
struct IValueProvider {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual FValueView* GetValue();  // slot 9 -> vtable offset 0x48
};

// The context argument is not read by this function; the provider arrives in
// the second integer argument register.
int ReadProviderValue(void* UnusedContext, IValueProvider* Provider) {
    if (Provider == nullptr) {
        return 0;
    }
    return Provider->GetValue()->Value;
}
