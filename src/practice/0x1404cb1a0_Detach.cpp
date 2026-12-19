// src: reasoned from original.asm (47B, /O2 /GS-)
// Detaches the tracked object at offset 0xb0 and releases it.

struct Tracked {
    virtual void Release(int flags);
};

struct Owner {
    unsigned char reserved[0xb0]; // members this function never touches
    Tracked* tracked;

    bool Detach();
};

bool Owner::Detach() {
    Tracked* p = tracked;
    tracked = nullptr;
    if (p)
        p->Release(1);
    return true;
}
