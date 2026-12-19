// src: reasoned 0x1402d2d50 (original.asm: guard vs [rcx+0x48], virtual call [rax+0x18] on [rcx+0x38], byte store [rbx+0x50][idx*12+1]=0)
// Original size: 66 bytes | Flags: /O2 /GS-

struct Watcher {
#define V(n) virtual void v##n(int) {}
    V(0) V(1) V(2) V(3) V(4)
#undef V
};

struct Item {            // 12-byte element
    char lead;
    char flag;           // offset 1, cleared by this fn
    char tail[10];
};

struct Owner {
    char Pad00[0x38];
    Watcher* watcher;    // +0x38
    char Pad40[0x08];
    int count;           // +0x48
    char Pad4C[0x04];
    Item* items;         // +0x50

    void ClearSlot(unsigned char idx); // 0x1402d2d50
};

void Owner::ClearSlot(unsigned char idx) {
    if (idx < count) {
        if (watcher)
            watcher->v3(idx);
        items[idx].flag = 0;
    }
}
