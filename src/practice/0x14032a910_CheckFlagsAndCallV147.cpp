// src: ghidra 0x14032a910
// Original size: 49 bytes
// Flags: /O2 /GS-
// Assembly:
// sub rsp, 0x28
// test byte [rcx+0xa8], 1
// je return_false
// test byte [rcx+0x250], 0x20
// jne return_true
// mov rax, [rcx]
// call [rax+0x498]        ; virtual slot 147 (0x498/8)
// test eax, eax
// je return_false
// mov al, 1
// add rsp, 0x28
// ret
// return_false:
// xor al, al
// add rsp, 0x28
// ret

#define V(n) virtual void v##n() {}

struct IVTable147 {
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7)
    V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15)
    V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23)
    V(24) V(25) V(26) V(27) V(28) V(29) V(30) V(31)
    V(32) V(33) V(34) V(35) V(36) V(37) V(38) V(39)
    V(40) V(41) V(42) V(43) V(44) V(45) V(46) V(47)
    V(48) V(49) V(50) V(51) V(52) V(53) V(54) V(55)
    V(56) V(57) V(58) V(59) V(60) V(61) V(62) V(63)
    V(64) V(65) V(66) V(67) V(68) V(69) V(70) V(71)
    V(72) V(73) V(74) V(75) V(76) V(77) V(78) V(79)
    V(80) V(81) V(82) V(83) V(84) V(85) V(86) V(87)
    V(88) V(89) V(90) V(91) V(92) V(93) V(94) V(95)
    V(96) V(97) V(98) V(99) V(100) V(101) V(102) V(103)
    V(104) V(105) V(106) V(107) V(108) V(109) V(110) V(111)
    V(112) V(113) V(114) V(115) V(116) V(117) V(118) V(119)
    V(120) V(121) V(122) V(123) V(124) V(125) V(126) V(127)
    V(128) V(129) V(130) V(131) V(132) V(133) V(134) V(135)
    V(136) V(137) V(138) V(139) V(140) V(141) V(142) V(143)
    V(144) V(145) V(146)
    // slot 147 at offset 0x498
    virtual int v147() = 0;
};

// Class layout matching offsets 0xA8 and 0x250 from 'this' (rcx)
// vtable at offset 0 (inherited), so fields start at offset 8
// src: reasoned from test byte offsets in assembly
struct CheckFlagsClass : IVTable147 {
    char pad_a8[0xA8 - 8];     // +0xA8: test bit 0 (vptr at 0-7)
    unsigned char flags_a8;
    char pad_250[0x250 - 0xA8 - 1];  // +0x250: test bit 5 (0x20)
    unsigned char flags_250;
};

// src: reasoned from assembly - returns bool, checks two flag bytes, calls virtual slot 147
// Q14: explicit branch structure matches original je/jne polarity and shared epilogue
bool CheckFlagsAndCallV147(CheckFlagsClass* this_ptr) {
    // test byte [rcx+0xa8], 1 / je return_false
    if ((this_ptr->flags_a8 & 1) == 0) {
        goto return_false;
    }
    // test byte [rcx+0x250], 0x20 / jne return_true
    if (this_ptr->flags_250 & 0x20) {
        goto return_true;
    }
    // mov rax, [rcx] / call [rax+0x498] / test eax, eax / je return_false
    if (this_ptr->v147() == 0) {
        goto return_false;
    }
return_true:
    // mov al, 1
    return true;
return_false:
    // xor al, al
    return false;
}
