// address: 0x140468200
// name: UCepWeatherComponent_DeletingDestructor
// uses: UCepWeatherComponent_Destructor = 0x140466340
// uses: FMemoryFree = 0x1404ec100
#include "core.h"

void UCepWeatherComponent_Destructor(void* ptr);
void FMemoryFree(void* ptr);

void* UCepWeatherComponent_DeletingDestructor(void* ptr, uint32 freeIt)
{
    UCepWeatherComponent_Destructor(ptr);
    if (freeIt & 1u)
    {
        FMemoryFree(ptr);
    }
    return ptr;
}
