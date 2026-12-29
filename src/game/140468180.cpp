// address: 0x140468180
// name: UAirComponent_DeletingDestructor
// uses: Unknown_1402b2930 = 0x1402b2930
// uses: FMemoryFree = 0x1404ec100
// Several classes share this vtable entry.
#include "core.h"

void Unknown_1402b2930(void* ptr);
void FMemoryFree(void* ptr);

void* UAirComponent_DeletingDestructor(void* ptr, uint32 freeIt)
{
    Unknown_1402b2930(ptr);
    if (freeIt & 1u)
    {
        FMemoryFree(ptr);
    }
    return ptr;
}
