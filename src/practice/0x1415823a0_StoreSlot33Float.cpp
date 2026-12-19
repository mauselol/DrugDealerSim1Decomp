// src: reasoned from original.asm (39B, /O2 /GS-); Ghidra signature void StoreSlot33Float() misses both params
// Original size: 39 bytes
// Flags: /O2 /GS-
// Evidence:
//   mov rbx,rcx / mov rcx,[rdx] / test rcx,rcx / je  -> if (*src != nullptr), dst (param1) spilled to rbx
//   mov rax,[rcx] / call [rax+0x108]                 -> virtual call slot 0x108/8 = 33, this=rcx, returns float in xmm0
//   mov rax,[rbx] / movss [rax],xmm0                 -> **(float**)dst = result  (4-byte store = float)

// Q14: vtable needs 33 leading slots so slot 33 lands at vtable+0x108; earlier slots are never called here
#define V(n) virtual void v##n() {}

struct Obj {
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9)
    V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19)
    V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29)
    V(30) V(31) V(32)
    virtual float v33();   // slot 33 @ vtable+0x108, returns float in xmm0
};

void StoreSlot33Float(float** dst, Obj** src) {
    Obj* obj = *src;
    if (obj != nullptr) {
        float f = obj->v33();
        **dst = f;
    }
}
