// src: reasoned from original.asm of 0x1404fdcb0 (Ghidra prototype is empty;
// the register reads show exactly one pointer argument in rcx).
// 48B loop: walk a chain of virtual objects. Per node:
//   call [vtable+0x48]  -> vtable slot 9,  void method (no result used)
//   call [vtable+0x50]  -> vtable slot 10, returns the next node pointer
// Slots 0..8 are never touched by this function; they only fix the layout.
// Virtuals are declared (not defined) so this TU emits just the one function.
struct ChainNode {
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Process();        // slot 9  -> +0x48
    virtual ChainNode* GetNext();  // slot 10 -> +0x50
};

void ProcessChain(ChainNode** head) {
    ChainNode* node = *head;
    while (node != nullptr) {
        node->Process();
        node = node->GetNext();
    }
}
