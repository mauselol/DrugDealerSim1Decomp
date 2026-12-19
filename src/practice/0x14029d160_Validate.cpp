// src: reasoned 0x14029d160 - validate a child's stored value against an expected
// int by way of a vtable query that writes an out-param.
// Evidence (original.bin):
//   rcx=[rcx+0x18] (p) ; ebx=r8d (arg3) ; if(!p) false
//   rax=[p+0] (Field0) ; r9=&local ; rcx=[p+0x10] (child) ; dword local=0
//   [rsp+0x20]=rax ; r10=[rcx] ; call [r10+0x50] ; if(!al) false
//   cmp [rsp+0x40],ebx ; jne false ; mov al,1
struct Inner;
typedef bool (*InnerFn)(Inner* Self, int A, int B, int* Out, long long Extra);
struct Inner {
    InnerFn* VTable; // +0x00
};
struct Child {
    long long Field0;           // +0x00
    char Pad08[0x10 - 0x08];   // +0x08
    Inner* Target;              // +0x10
};
struct Owner {
    char Pad00[0x18];
    Child* Child;               // +0x18
};
enum : int { SlotQuery = 0x50 / 8 };

bool Validate(Owner* Self, int A2, int A3) {
    Child* p = Self->Child;
    if (p == nullptr) return false;
    long long Field0 = p->Field0;
    Inner* Target = p->Target;
    int Out = 0;
    bool Ok = Target->VTable[SlotQuery](Target, A2, A3, &Out, Field0);
    if (!Ok) return false;
    if (Out != A3) return false;
    return true;
}
