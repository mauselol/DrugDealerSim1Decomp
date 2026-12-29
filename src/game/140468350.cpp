// address: 0x140468350
// name: UNextSingleton_DeletingDestructor
// uses: FMemoryFree = 0x1404ec100
// uses: Unknown_14072e540 = 0x14072e540
#include "core.h"

extern void FMemoryFree(void*);
extern void Unknown_14072e540(void*);

void* UNextSingleton_DeletingDestructor(void* self, int32 aFlag)
{
    uint8* p = (uint8*)self;
    void* ptr = *(void**)(p + 0x108);
    if (ptr)
        FMemoryFree(ptr);
    ptr = *(void**)(p + 0xf8);
    if (ptr)
        FMemoryFree(ptr);
    ptr = *(void**)(p + 0xe8);
    if (ptr)
        FMemoryFree(ptr);
    Unknown_14072e540(self);
    if (aFlag & 1)
        FMemoryFree(self);
    return self;
}
