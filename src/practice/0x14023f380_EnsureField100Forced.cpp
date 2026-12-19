// src: reasoned from original.asm 0x14023f380
// 58 bytes: lazy initializer for the pointer published at +0x100.
//   - the null test reads the slot plainly  (cmp qword ptr [rcx+0x100], 0)
//   - when null and forced, vtable slot +0x338 is dispatched (this in rcx)
//   - every return re-reads the slot through its volatile view, since it can
//     be published by another thread at any time (three loads in total).
// Q14: the volatile view of the union expresses those independent re-loads;
//      a plain field lets v141 cache the first load and merge the epilogues.
// Flags: /O2 /GS-

struct Owner;

// Layout of the object's vtable; only the slot at +0x338 is used here.
struct OwnerVTable {
    void (*slots[0x338 / sizeof(void*)])(Owner* self);
    void (*EnsureField100)(Owner* self);  // +0x338
};

// Pointer slot written by a publisher and read here: the plain view is used
// for the fast null test, the volatile view for the actual returned reads.
union PublishedPointer {
    void* Value;              // +0x100 plain view
    void* volatile Observed;  // Q14: volatile view, never cached across paths
};

struct Owner {
    OwnerVTable* vt;            // +0x00
    void* reserved008[0x1f];     // +0x08 .. +0xff (unused by this function)
    PublishedPointer Field100;  // +0x100
};

void* EnsureField100(Owner* self, bool force) {
    if (self->Field100.Value == nullptr && force) {
        self->vt->EnsureField100(self);
    }
    return self->Field100.Observed;
}
