// src: reasoned 0x14029ea60 - delegate invoker: forwards the target object, one
// caller argument and a reference-counted captured pointer to a stored function,
// then reports success.
// Evidence: same body as 0x14029e9f0 (fn at [rcx+0x10], object at [rcx+8], captured
// {pointer, controller} at [rcx+0x18]/[rcx+0x20], controller shared count at +8
// incremented, 16-byte copy at [rsp+0x20] passed in r8) followed by mov al,1.

struct RefController {
    virtual ~RefController();
    int SharedReferenceCount;   // +0x08
    int WeakReferenceCount;     // +0x0C
};

struct SharedPtr {
    void* Object;               // +0x00
    RefController* Controller;  // +0x08
};

struct DelegateInstance {
    void* VTable;                                   // +0x00
    void* UserObject;                               // +0x08
    void (*Method)(void*, void*, SharedPtr*);        // +0x10
    SharedPtr Captured;                             // +0x18
};

bool ExecuteIfSafe(DelegateInstance* Self, void* Arg) {
    void* UserObject = Self->UserObject;
    auto Method = Self->Method;
    SharedPtr Captured;
    Captured.Object = Self->Captured.Object;
    RefController* Controller = Self->Captured.Controller;
    Captured.Controller = Controller;
    if (Controller != nullptr) {
        ++Controller->SharedReferenceCount;
    }
    Method(UserObject, Arg, &Captured);
    return true;
}
