// src: reasoned 0x1414876f0 - calls virtual slot 0x88 on the provider held at
// this+0x90, then subtracts the base value at this+0xa8 from the result.
// Q5: interface/owner are local skeletons (debt until promoted to headers).

struct IProvider {
#define VSLOT(n) virtual void Slot##n();
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7)
    VSLOT(8) VSLOT(9) VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15)
    VSLOT(16)
    virtual __int64 Value();  // slot 17 -> vtable offset 0x88
#undef VSLOT
};

struct COwner {
    unsigned char reserved[0x90];
    IProvider* provider;      // 0x90
    unsigned char reserved2[0x10];
    __int64 base;             // 0xa8
    __int64 GetValue();
};

__int64 COwner::GetValue() {
    return provider->Value() - base;
}
