// src: reasoned 0x1412b4fa0
// Original size: 40 bytes; flags: /O2 /GS-
// Disassembly:
//   cmp byte ptr [rcx+0x1be], 2 ; je false
//   mov rax, [rcx]             ; vtable
//   call qword ptr [rax+0x4a8]  ; slot index 0x4a8/8 = 149, returns int
//   test eax, eax ; jne false
//   mov al, 1 ; ret            ; true
//   false: xor al, al ; ret
// So: a predicate that bails out on a state byte and on one virtual slot.

struct FActorView;

// Vtable entry: takes the object, returns an int status (original tests eax).
typedef int (*ActorSlotFn)(FActorView* self);

enum : int {
    SlotCanProceed = 0x4a8 / sizeof(void*),   // vtable slot 149
};

enum : unsigned char {
    StateBlocked = 2,                        // value tested against State
};

// Q5 debt: only the members this function touches are named; the rest of the
// class layout has not been mapped into the shared headers yet.
struct FActorView {
    ActorSlotFn*    VTable;                  // +0x000
    unsigned char   Unmapped[0x1b6];          // +0x008 .. +0x1bd
    unsigned char   State;                   // +0x1be
};

bool CanProceed(FActorView* self) {
    if (self->State == StateBlocked) {
        return false;
    }
    if (self->VTable[SlotCanProceed](self) != 0) {
        return false;
    }
    return true;
}
