// src: ghidra 0x141591610 + reasoned from asm
// Original size: 38 bytes
// Flags: /O2 /GS-
// Null-check forwarder: loads this->field0, calls vtable slot 34 (0x110), returns !result
// Signature: bool IsConditionFalse(Outer* thisptr)

#define V(n) virtual void v##n() {}

struct IInner {
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9)
    V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19)
    V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29)
    V(30) V(31) V(32) V(33)
    // Slot 34 (0x110/8): returns bool
    virtual bool CheckCondition() = 0;
};

struct Outer {
    IInner* inner;  // offset 0 - src: mov rcx, [rcx]
};

bool IsConditionFalse(Outer* thisptr) {
    // src: asm - sub rsp,0x28; mov rcx,[rcx]; test rcx,rcx; je false_label; mov rax,[rcx]; call [rax+0x110]; test al,al; sete al; ret; false_label: xor al,al; ret
    // Q14: Structure with explicit null check jumping to end to match original je polarity
    IInner* inner = thisptr->inner;
    if (inner != nullptr) {
        return !inner->CheckCondition();
    }
    return false;
}
