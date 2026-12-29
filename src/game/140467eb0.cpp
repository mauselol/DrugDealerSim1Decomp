// address: 0x140467eb0
// name: ATriggeredDrugEffect_DeletingDestructor
// uses: FMemoryFree = 0x1404ec100
// uses: DestroyEffectSetElements = 0x140465c80
// uses: Unknown_1402b1ce0 = 0x1402b1ce0
// Several classes share this vtable entry.
#include "core.h"

struct EffectSet
{
    uint8 Elements[0x38];
    int32 InlineHash;
    int32* Hash;
    int32 HashSize;
};

void FMemoryFree(void* ptr);
void DestroyEffectSetElements(void* elements);
void Unknown_1402b1ce0(void* self);

void* ATriggeredDrugEffect_DeletingDestructor(void* self, int32 flags)
{
    EffectSet* set = (EffectSet*)((uint8*)self + 0x358);
    set->HashSize = 0;
    if (set->Hash)
        FMemoryFree(set->Hash);
    DestroyEffectSetElements(set->Elements);
    Unknown_1402b1ce0(self);
    if (flags & 1)
        FMemoryFree(self);
    return self;
}
