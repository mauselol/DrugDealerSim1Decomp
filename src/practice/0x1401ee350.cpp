// src: reasoned from original.asm 0x1401ee350
// 44 bytes: guard a stored callback at +0x10, call it with the two
// stored arguments at +0x18/+0x20, then OR bit0 of the flags at +0x28
// when the callback reports failure (result == 0).
// Flags: /O2 /GS-

struct CallbackHolder {
    void* Field00;
    void* Field08;
    int (*Callback10)(void*, void*);
    void* Arg18;
    void* Arg20;
    unsigned int Flags28;
};

void InvokeCallback(CallbackHolder* self) {
    if (self->Callback10 != nullptr) {
        int result = self->Callback10(self->Arg18, self->Arg20);
        self->Flags28 |= (result == 0);
    }
}
