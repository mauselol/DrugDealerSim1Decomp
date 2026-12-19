// src: reasoned 0x140312810 - virtual dispatch thunk: copies a {double,int}
// payload into a stack temporary and calls vtable slot +0x568.

struct FPayload {
    double Value;  // +0x00
    int Tag;       // +0x08
};

struct FDispatcher;

typedef void (*FDispatchFn)(FDispatcher* Self, FPayload* Payload);

struct FDispatcher {
    FDispatchFn* VTable;  // +0x00
};

void DispatchPayload(FDispatcher* Self, const FPayload* Payload) {
    FPayload Copy;
    Copy.Value = Payload->Value;
    Copy.Tag = Payload->Tag;
    FDispatchFn Fn = *(FDispatchFn*)((char*)Self->VTable + 0x568);
    Fn(Self, &Copy);
}
