// src: reasoned from original.asm 0x14023b080
// 61 bytes: intrusive reference-count release - drop the strong count at
// +0x08, run the virtual destructor (slot 0) at zero, then drop the weak
// count at +0x0c and tail-call the virtual deallocator (slot 1) with 1.
// Flags: /O2 /GS-

struct RefCounted {
    virtual void Destroy();
    virtual void FreeMemory(int flags);
    int StrongCount;  // +0x08
    int WeakCount;    // +0x0c
};

struct Holder {
    void* Field0;
    RefCounted* Object8;
};

void ReleaseObject(Holder* self) {
    RefCounted* object = self->Object8;
    if (object == nullptr) {
        return;
    }
    if (--object->StrongCount == 0) {
        object->Destroy();
        if (--object->WeakCount == 0) {
            object->FreeMemory(1);
        }
    }
}
