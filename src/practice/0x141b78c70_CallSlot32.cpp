// src: reasoned
// Reconstructed from original.asm (36 bytes, /O2 /GS-):
//   push rbx; sub rsp, 0x20        ; frame: rbx saved + 0x20 shadow space
//   mov rax, [rdx]                 ; rax = Dispatcher vtable pointer
//   mov r8, rdx                    ; r8 = Dispatcher (shuffle temp)
//   mov rbx, rcx                   ; rbx = Entry (live across the call)
//   mov rdx, rcx                   ; call arg1 = Entry
//   mov rcx, r8                    ; call this = Dispatcher
//   call [rax + 0x100]             ; vtable slot 32 (0x100 = 32*8); indirect, no reloc
//   mov rax, rbx                   ; return Entry
//   add rsp, 0x20; pop rbx; ret
//
// Byte-identical to sibling 0x141b78bc0 except the call displacement
// (slot 32 here vs slot 35 there). Shape precedents:
// library/patterns/vtable-dispatch-thunks.md (real virtual call against a named
// skeleton byte-matches; the r8 scratch shuffle is what cl141 /O2 consistently
// emits) and library/patterns/roster-n138-notes.md (0x140745400: (Argument,
// Object) param order produces this shuffle). Declaration-only slots emit no
// bodies and no vtable, so .text$mn holds just this function.
#define V(n) virtual void Slot##n(void*);
struct IDispatch {
    V(000) V(001) V(002) V(003) V(004) V(005)
    V(006) V(007) V(008) V(009) V(010) V(011)
    V(012) V(013) V(014) V(015) V(016) V(017)
    V(018) V(019) V(020) V(021) V(022) V(023)
    V(024) V(025) V(026) V(027) V(028) V(029)
    V(030) V(031) V(032)
};
#undef V

// Passes Entry to Dispatcher's slot-32 virtual, then hands Entry back to caller.
void* CallSlot32(void* Entry, IDispatch* Dispatcher) {
    Dispatcher->Slot032(Entry);
    return Entry;
}