// src: reasoned â€” load [this+0x1918] inner pointer, virtual call at [vtable+0x20] (slot 4)
// passing &outParam as second arg (rdx), init outParam=0, return the value written through the pointer
// provenance: ghidra
// Q14: /O2 /GS-; virtual call with output pointer param; return value via eax from memory, no tail-call
struct InnerView {
    virtual ~InnerView();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void TargetVFunc(int* output);  // slot 4 -> offset 0x20
};

struct OuterView {
    void* VTable;             // +0x00
    char pad_0x08[0x1910];    // +0x08 .. +0x1917
    InnerView* Field0x1918;   // +0x1918
};

int CallSlot4WithOutParam(OuterView* self) {
    InnerView* inner = self->Field0x1918;
    int outValue = 0;
    inner->TargetVFunc(&outValue);
    return outValue;
}
