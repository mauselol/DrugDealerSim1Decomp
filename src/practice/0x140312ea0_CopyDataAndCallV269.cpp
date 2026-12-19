// src: ghidra 0x140312ea0
// Original size: 49 bytes
// Flags: /O2 /GS-
// Assembly:
// sub rsp, 0x48
// mov rax, [rsp+0x70]        ; 5th stack param (ptr to 16-byte data)
// lea r10, [rsp+0x30]        ; local buffer addr
// mov [rsp+0x28], r10        ; arg6 = &local_buf
// mov byte [rsp+0x20], r9b   ; arg5 = low byte of 4th reg param
// xor r9d, r9d               ; r9 = 0 (arg4)
// movups xmm0, [rax]         ; load 16 bytes unaligned
// mov rax, [rcx]             ; vtable
// movaps [rsp+0x30], xmm0    ; store 16 bytes aligned
// call [rax+0x868]           ; virtual slot 269 (0x868/8)
// add rsp, 0x48
// ret

#define V(n) virtual void v##n() {}

struct IVTable269 {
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
    V(144) V(145) V(146) V(147) V(148) V(149) V(150) V(151)
    V(152) V(153) V(154) V(155) V(156) V(157) V(158) V(159)
    V(160) V(161) V(162) V(163) V(164) V(165) V(166) V(167)
    V(168) V(169) V(170) V(171) V(172) V(173) V(174) V(175)
    V(176) V(177) V(178) V(179) V(180) V(181) V(182) V(183)
    V(184) V(185) V(186) V(187) V(188) V(189) V(190) V(191)
    V(192) V(193) V(194) V(195) V(196) V(197) V(198) V(199)
    V(200) V(201) V(202) V(203) V(204) V(205) V(206) V(207)
    V(208) V(209) V(210) V(211) V(212) V(213) V(214) V(215)
    V(216) V(217) V(218) V(219) V(220) V(221) V(222) V(223)
    V(224) V(225) V(226) V(227) V(228) V(229) V(230) V(231)
    V(232) V(233) V(234) V(235) V(236) V(237) V(238) V(239)
    V(240) V(241) V(242) V(243) V(244) V(245) V(246) V(247)
    V(248) V(249) V(250) V(251) V(252) V(253) V(254) V(255)
    V(256) V(257) V(258) V(259) V(260) V(261) V(262) V(263)
    V(264) V(265) V(266) V(267) V(268)
    // slot 269 at offset 0x868 - takes 6 args including this:
    // rcx=this, rdx=arg2, r8=arg3, r9=0, [rsp+0x20]=byte, [rsp+0x28]=ptr
    virtual void v269(void* a2, void* a3, int a4, unsigned char a5, void* a6) = 0;
};

// 16-byte data structure passed by pointer (5th stack param)
// src: reasoned from movups/movaps 16-byte copy
struct Data16 {
    char bytes[16];
};

// src: reasoned from assembly - rcx=this, rdx=arg2, r8=arg3, r9=arg4, [rsp+0x28]=arg5(ptr to Data16)
// Q14: virtual call preserves rdx/r8, clears r9 to 0, passes arg4 low byte and &local_buf on stack
void CopyDataAndCallV269(IVTable269* this_ptr, void* arg2, void* arg3, unsigned char arg4, Data16* arg5) {
    // Q14: align local buffer to 16 bytes to force movaps store (0f 29) not movups (0f 11)
    __declspec(align(16)) Data16 local_buf;
    // movups xmm0, [arg5] -> movaps [rsp+0x30], xmm0
    local_buf = *arg5;  // 16-byte copy via xmm registers
    // Virtual call: rcx=this, rdx=arg2, r8=arg3, r9=0, [rsp+0x20]=arg4, [rsp+0x28]=&local_buf
    this_ptr->v269(arg2, arg3, 0, arg4, &local_buf);
}
