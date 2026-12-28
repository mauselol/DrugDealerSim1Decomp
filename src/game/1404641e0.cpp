// address: 0x1404641e0
// name: Unknown_1404641e0
// No known name and no clue which class this constructor belongs to: calls Unknown_14073aa70(this), then
// Unknown_14126f590(this, result), sets byte [this+0x3c] |= 2, installs vtables 0x141fa1f60 at [this] and
// 0x141fa2318 at [this+0x28], and returns this.
// uses: Unknown_14073aa70 = 0x14073aa70
// uses: Unknown_14126f590 = 0x14126f590
// uses: VTable_141fa1f60 = 0x141fa1f60
// uses: VTable_141fa2318 = 0x141fa2318
#include "core.h"

void* Unknown_14073aa70(void* self);
void Unknown_14126f590(void* self, void* arg);
extern uint64 VTable_141fa1f60;
extern uint64 VTable_141fa2318;

void* Unknown_1404641e0(void* self)
{
    uint8* p = (uint8*)self;
    void* first = Unknown_14073aa70(self);
    Unknown_14126f590(self, first);
    p[0x3c] |= 2;
    *(void**)p = (void*)&VTable_141fa1f60;
    *(void**)(p + 0x28) = (void*)&VTable_141fa2318;
    return p;
}
