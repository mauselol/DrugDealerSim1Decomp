// 0x141B78DC0 - Argument swap forwarder: calls vtable slot 29 (offset 0xE8) on a2 with a1 as arg, returns a1
// src: reasoned from original.asm analysis - push rbx, sub rsp 0x20, mov rax,[rdx], mov r8,rdx, mov rbx,rcx, mov rdx,rcx, mov rcx,r8, call [rax+0xE8], mov rax,rbx, add rsp 0x20, pop rbx, ret

class IUnknown {
public:
    #define V(n) virtual void v##n(void*) {}
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9)
    V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19)
    V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29)  // slot 29 = offset 0xE8
    #undef V
};

void* __fastcall ForwardSwappedSlot29(void* a1, IUnknown* a2) {
    // Q14: argument swap forwarder pattern - callee is a2 (this), a1 passed as parameter
    a2->v29(a1);
    return a1;  // src: mov rax, rbx (rbx holds original rcx/a1)
}
