// src: reasoned from original.asm - intrusive reference-count release with a
// virtual destroy callback at vtable offset 0xe8.

struct RefCounted {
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
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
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
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Destroy(int deleting);

    void* Owner;
    unsigned RefCount;
};

unsigned Release(RefCounted* self) {
    unsigned remaining = --self->RefCount;
    if (remaining == 0)
        self->Destroy(1);
    return remaining;
}
