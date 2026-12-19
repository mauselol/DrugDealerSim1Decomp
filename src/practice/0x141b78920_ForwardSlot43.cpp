// src: reasoned 0x141b78920
// Original: push rbx / sub rsp,0x20 / call [rax+0x158] / return rcx
// Shape: forwarder that invokes vtable slot 43 of the 2nd object, passing the
// 1st object as the argument, and returns the 1st object unchanged.

struct Payload;

// Abstract dispatcher: slot 43 (0x158) is the only one we call.
struct Dispatcher {
#define V(n) virtual void slot##n(Payload*) = 0;
    V(0);  V(1);  V(2);  V(3);  V(4);  V(5);  V(6);  V(7);  V(8);  V(9);
    V(10); V(11); V(12); V(13); V(14); V(15); V(16); V(17); V(18); V(19);
    V(20); V(21); V(22); V(23); V(24); V(25); V(26); V(27); V(28); V(29);
    V(30); V(31); V(32); V(33); V(34); V(35); V(36); V(37); V(38); V(39);
    V(40); V(41); V(42); V(43);
#undef V
};

Payload* Forward(Payload* a, Dispatcher* b) {
    b->slot43(a);
    return a;
}
