// src: reasoned - vtable-dispatch helper recovered from original.asm + Ghidra.
// Evidence: original.asm shows `mov rcx,[rcx-0x88]; mov rax,[rcx]; call [rax+0x418]`
// (a virtual call through slot 0x418 = 131*8 on an object fetched 0x88 bytes before
// the first argument), then `mov dword [rbx+8],0` and `return rbx`. Ghidra agrees:
//   (**(code**)(**(longlong**)(param_1-0x88) + 0x418))(); *(undefined4*)(param_2+8)=0; return param_2;
// The dispatch object's exact class is unknown (shipping build strips RTTI), so the
// vtable is modelled with pure-virtual slots; slot 131 is the invoked method. Pure
// virtuals emit no code, so only this function lands in .text (byte-match verified).

#define SLOT(n) virtual void slot##n() = 0;

// Object reached at (context - 0x88); its vtable slot 131 is invoked with the result.
struct FDispatchTarget {
    SLOT(0) SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19)
    SLOT(20) SLOT(21) SLOT(22) SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27) SLOT(28) SLOT(29)
    SLOT(30) SLOT(31) SLOT(32) SLOT(33) SLOT(34) SLOT(35) SLOT(36) SLOT(37) SLOT(38) SLOT(39)
    SLOT(40) SLOT(41) SLOT(42) SLOT(43) SLOT(44) SLOT(45) SLOT(46) SLOT(47) SLOT(48) SLOT(49)
    SLOT(50) SLOT(51) SLOT(52) SLOT(53) SLOT(54) SLOT(55) SLOT(56) SLOT(57) SLOT(58) SLOT(59)
    SLOT(60) SLOT(61) SLOT(62) SLOT(63) SLOT(64) SLOT(65) SLOT(66) SLOT(67) SLOT(68) SLOT(69)
    SLOT(70) SLOT(71) SLOT(72) SLOT(73) SLOT(74) SLOT(75) SLOT(76) SLOT(77) SLOT(78) SLOT(79)
    SLOT(80) SLOT(81) SLOT(82) SLOT(83) SLOT(84) SLOT(85) SLOT(86) SLOT(87) SLOT(88) SLOT(89)
    SLOT(90) SLOT(91) SLOT(92) SLOT(93) SLOT(94) SLOT(95) SLOT(96) SLOT(97) SLOT(98) SLOT(99)
    SLOT(100) SLOT(101) SLOT(102) SLOT(103) SLOT(104) SLOT(105) SLOT(106) SLOT(107) SLOT(108) SLOT(109)
    SLOT(110) SLOT(111) SLOT(112) SLOT(113) SLOT(114) SLOT(115) SLOT(116) SLOT(117) SLOT(118) SLOT(119)
    SLOT(120) SLOT(121) SLOT(122) SLOT(123) SLOT(124) SLOT(125) SLOT(126) SLOT(127) SLOT(128) SLOT(129)
    SLOT(130)
    virtual void Invoke(void* result) = 0;   // vtable slot 131 -> call [vtable+0x418]
};

void* DispatchInvoke(void* context, void* result) {
    // Q14: raw-offset casts below are required (object/field types unknown); shape only.
    FDispatchTarget* target = *(FDispatchTarget**)((char*)context - 0x88);
    target->Invoke(result);
    *(int*)((char*)result + 8) = 0;
    return result;
}