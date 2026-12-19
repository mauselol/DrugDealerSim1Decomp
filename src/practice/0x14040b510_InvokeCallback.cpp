// src: reasoned 0x14040b510
// Byte-exact at MSVC v141 /Od /GS- (71 bytes). Unoptimized build: the parameter
// home store (mov [rsp+8],rcx) and the reload-after-sub-rsp are the /Od
// signature. Flag probe: /O2 /GS- collapses this to a 31-byte direct member call
// (mov rcx,[rax+8]; call [rax+0x10]); only /Od keeps the staged form.
struct FCallbackView {
    void* VTable;       // +0x00 (placeholder; this function never reads it)
    void* Context;      // +0x08
    void (*Fn)(void*);  // +0x10
};

// Invokes the callback stored in Self, passing Self->Context as its argument.
// Q14: the original stages the loaded Context and Fn through a SECOND pair of
// stack slots before the indirect call (mov [rsp+0x30],[rsp+0x20] and
// mov [rsp+0x38],[rsp+0x28], then call [rsp+0x38]). These two meaning-preserving
// temporaries reproduce that staging. A 16-byte struct copy does NOT reproduce
// it (cl141 /Od emits rep movsb + push rsi/rdi), and calling the loaded locals
// directly yields a 51-byte form, so the staging has to be separate assignments.
void InvokeCallback(const FCallbackView* Self) {
    void* LoadedContext = Self->Context;
    void (*LoadedFn)(void*) = Self->Fn;
    void* CallContext = LoadedContext;
    void (*CallFn)(void*) = LoadedFn;
    CallFn(CallContext);
}
