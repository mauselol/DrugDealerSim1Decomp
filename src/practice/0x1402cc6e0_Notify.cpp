// src: reasoned from original.asm (two indirect dispatches through a table at [obj])
// 0x1402cc6e0 - 54 bytes, flags /O2 /GS-
//
// rcx = a1, rdx = a2, r8 = a3. a2 is null-checked first. The body calls a1's
// table slot 0x6a0/8 = 212 with a3, then a2's slot 0x6b8/8 = 215 with the int
// result. a2's table pointer is reloaded after the first call (mov r8,[rbx]),
// i.e. the dispatches are plain indirect calls through a loaded table, not
// C++ virtual calls (cl141 hoists those).
//
// The leading `mov dword ptr [rsp+0x38], 0` is a relaxed atomic store: cl141
// places a 4-byte atomic local in the dead home slot of rdx and keeps the
// store (a plain `int x = 0;` is dropped). Exact store + register allocation
// reproduced by std::atomic<int>::store(0, memory_order_relaxed).

#include <atomic>

typedef int  (*Slot212)(void* self, void* arg);
typedef void (*Slot215)(void* self, int value);

struct Object {
    void** dispatch; // 0x00: table of function pointers
};

void Notify(Object* a1, Object* a2, void* a3) {
    if (a2 == nullptr)
        return;
    std::atomic<int> pending;
    pending.store(0, std::memory_order_relaxed);
    int result = ((Slot212)a1->dispatch[212])(a1, a3);
    ((Slot215)a2->dispatch[215])(a2, result);
}
