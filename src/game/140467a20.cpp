// address: 0x140467a20
// name: AAirProfile_DeletingDestructor
// uses: Unknown_1402b1ce0 = 0x1402b1ce0
// uses: FMemoryFree = 0x1404ec100
// Several classes share this vtable entry.
#include "core.h"

void Unknown_1402b1ce0(void* ptr);
void FMemoryFree(void* ptr);

void* AAirProfile_DeletingDestructor(void* ptr, uint32 freeIt)
{
    Unknown_1402b1ce0(ptr);
    if (freeIt & 1u)
    {
        FMemoryFree(ptr);
    }
    return ptr;
}
