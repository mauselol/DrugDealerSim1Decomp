// src: reasoned from the disassembly - a three-hop owner chain reaches an
// object with a virtual identity accessor (vtable slot 1); its first 64-bit
// field is compared for equality against the key stored at +0x8 of the other
// argument.

// Object returned by the virtual accessor: only its leading 64-bit identity
// field is read.
struct FIdentity {
    long long Id;  // +0x0
};

// Interface with the virtual accessor used here (slot 1 -> vtable offset 0x8).
struct IIdentityProvider {
    virtual void Reserved0();
    virtual FIdentity* GetIdentity();  // slot 1
};

// Middle node of the owner chain; it holds the provider at +0x18.
struct FOwnerNode {
    unsigned char Unknown00[0x18];  // storage this function never touches
    IIdentityProvider* Provider;    // +0x18
};

// Second hop of the chain.
struct FInnerOwner {
    FOwnerNode* Node;  // +0x0
};

// First hop of the chain (the object itself).
struct FOuterOwner {
    FInnerOwner* Inner;  // +0x0
};

// Key holder: the compared value lives at +0x8.
struct FKeyedValue {
    unsigned char Unknown00[0x8];  // storage this function never touches
    long long Key;                 // +0x8
};

bool MatchesKey(FOuterOwner* Owner, FKeyedValue* Keyed) {
    long long Key = Keyed->Key;
    return Key == Owner->Inner->Node->Provider->GetIdentity()->Id;
}
