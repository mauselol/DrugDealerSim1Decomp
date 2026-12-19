// 0x1403ebb10 - 67 bytes
// src: reasoned from original.asm analysis

#include <cstdint>
#include <emmintrin.h> // for __m128, _mm_loadu_ps, _mm_storeu_ps (movups)

#define V(n) virtual void v##n() {}

struct RefCounted { // src: reasoned - inc dword ptr [rax+8]
    int RefCount; // +0x08, src: inc dword ptr [rax+8]
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7)
};

using CallbackFn = void (*)(void* ctx, void* args); // src: call [rsp+0x38] with rcx, rdx

struct FContext { // src: reasoned - this layout from assembly
    void* VTable;         // +0x00
    void* Field08;        // +0x08, src: mov rdx,[rcx+8]
    CallbackFn Callback;  // +0x10, src: movups xmm0,[rcx+0x10]; call [rsp+0x38]
    int32_t CallbackArg;  // +0x18, src: movsxd rcx, dword ptr [rsp+0x40] (from xmm0+8)
    void* Field20;        // +0x20, src: mov rax,[rcx+0x20]; mov [rsp+0x20],rax
    RefCounted* Field28;  // +0x28, src: test rax; je; inc [rax+8]; mov [rsp+0x28],rax

    bool InvokeCallback(); // src: reasoned from original.asm
};

// Member function to match original's bare ret (not ret 0)
// src: reasoned from original.asm - sub rsp,0x58; mov rax,[rcx+0x20]; movups xmm0,[rcx+0x10]; ...
bool FContext::InvokeCallback() {
    // Load in exact original order to steer register allocation
    // 1. Field20 -> rax (original: mov rax,[rcx+0x20])
    void* field20 = Field20;

    // 2. Callback+CallbackArg -> xmm0 (original: movups xmm0,[rcx+0x10])
    // Q14: use __m128/_mm_loadu_ps to emit movups (not movdqu from _mm_loadu_si128)
    __m128 cb_data = _mm_loadu_ps(reinterpret_cast<const float*>(&Callback));

    // 3. Field08 -> rdx (original: mov rdx,[rcx+8])
    void* field08 = Field08;

    // Stack spill area - match original's [rsp+0x20]..[rsp+0x40] after sub rsp,0x58
    // Q14: compiler places spill array at offset 0x20 (spill$=32), so spill[0] = [rsp+0x20]
    // Reduce to 0x28 bytes (covers up to spill+0x20 for int32, spill+0x18 16-byte store ends at 0x28)
    char spill[0x28];
    *reinterpret_cast<void**>(spill + 0x00) = field20;                    // src: mov [rsp+0x20],rax
    _mm_storeu_ps(reinterpret_cast<float*>(spill + 0x18), cb_data);       // src: movups [rsp+0x38],xmm0

    // 4. Field28 -> rax (original: mov rax,[rcx+0x28]) - load AFTER spill stores to match order
    // Q14: load from spill slot to prevent compiler reordering Field28 load earlier
    *reinterpret_cast<RefCounted**>(spill + 0x08) = Field28;              // src: mov [rsp+0x28],rax
    RefCounted* field28 = *reinterpret_cast<RefCounted**>(spill + 0x08);  // load from spill like original tests rax

    if (field28 != nullptr) {                   // src: test rax,rax; je skip
        ++field28->RefCount;                    // src: inc dword ptr [rax+8]
    }

    // Original: movsxd rcx, dword ptr [rsp+0x40]; add rcx, rdx
    int32_t stacked_arg = *reinterpret_cast<int32_t*>(spill + 0x20);
    void* ctx = static_cast<char*>(field08) + stacked_arg;

    // Original: lea rdx, [rsp+0x20]; call qword ptr [rsp+0x38]
    CallbackFn stacked_cb = *reinterpret_cast<CallbackFn*>(spill + 0x18);
    stacked_cb(ctx, spill + 0x00);

    return true;                                // src: mov al,1
}
