// src: reasoned 0x1404cd6c0 - guarded element accessor:
//   if (count == 0) return false;
//   target = element; if (!target || !target->isReady()) return false;
//   return (count ? element : nullptr)->getResult();
// Layout decoded from original.asm: element +0x20, count +0x28.
// Target vtable slots: 0x20/8 = 4 (isReady), 0x48/8 = 9 (getResult).

struct Target;

struct Container {
    void* reserved00;   // +0x00  not touched by this function
    void* reserved08;   // +0x08
    void* reserved10;   // +0x10
    void* reserved18;   // +0x18
    Target* element;    // +0x20
    int count;          // +0x28
};

#define V(n) virtual void v##n() {}

struct Target {
    V(0) V(1) V(2) V(3)
    virtual bool isReady() { return false; }    // slot 4 (0x20)
    V(5) V(6) V(7) V(8)
    virtual bool getResult() { return false; }  // slot 9 (0x48)
};

bool CheckElement(Container* self) {
    if (self->count == 0)
        return false;
    Target* target = self->element;
    if (target == nullptr || !target->isReady())
        return false;
    // count is re-read after the virtual call; the original re-selects the
    // element and falls back to null before the final call.
    return (self->count ? self->element : nullptr)->getResult();
}
