// src: reasoned 0x1417c2690  (asm: indirect vcall at [rax+0x110], then 64->32-bit fold)
//
// Wrapper/hasher: notifies the owning object through virtual slot 34
// (byte offset 0x110), then folds an 8-byte key into a 32-bit hash:
//     hash = low32(key) + 23 * high32(key)
// 23 (0x17) is the odd multiplier seen in the original `imul eax, eax, 0x17`.

// Owner interface: only slot 34 is used here, so the earlier slots are
// declared as empty one-liners to keep the vtable layout exact.
struct KeyOwner {
#define V(n) virtual void v##n() {}
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15)
    V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29)
    V(30) V(31) V(32) V(33) V(34)
#undef V
};

unsigned int HashKey(KeyOwner* owner, unsigned long long* key) {
    owner->v34();                       // [rax+0x110]
    unsigned long long value = *key;
    return (unsigned int)value + (unsigned int)(value >> 32) * 23;
}
