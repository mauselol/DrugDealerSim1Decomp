// address: 0x140468280
// name: Unknown_140468280
// attempt: 15 of 195 bytes right, 25 of 43 instructions match
// A deleting destructor of an unknown class.
// uses: FMemoryFree = 0x1404ec100
// uses: Unknown_140465cf0 = 0x140465cf0
// uses: DestroyEffectSetElements = 0x140465c80
// uses: Unknown_1402b2930 = 0x1402b2930
#include "core.h"

void FMemoryFree(void* ptr);
void Unknown_140465cf0(void* elements);
void DestroyEffectSetElements(void* elements);
void Unknown_1402b2930(void* self);

static inline void FreeData(uint8* array)
{
    if (*(void**)array)
        FMemoryFree(*(void**)array);
}

void* Unknown_140468280(void* self, int32 flags)
{
    uint8* p = (uint8*)self;
    *(int32*)(p + 0x218) = 0;
    FreeData(p + 0x210);
    Unknown_140465cf0(p + 0x1d0);
    *(int32*)(p + 0x1c8) = 0;
    FreeData(p + 0x1c0);
    Unknown_140465cf0(p + 0x180);
    FreeData(p + 0x170);
    *(int32*)(p + 0x168) = 0;
    FreeData(p + 0x160);
    DestroyEffectSetElements(p + 0x120);
    Unknown_1402b2930(self);
    if (flags & 1)
        FMemoryFree(self);
    return self;
}
