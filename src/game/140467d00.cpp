// address: 0x140467d00
// name: AHumanoidActor_DeletingDestructor
// uses: AHumanoidActor_Destructor = 0x140465d60
// uses: FMemoryFree = 0x1404ec100
#include "core.h"

void AHumanoidActor_Destructor(void* ptr);
void FMemoryFree(void* ptr);

void* AHumanoidActor_DeletingDestructor(void* ptr, uint32 freeIt)
{
    AHumanoidActor_Destructor(ptr);
    if (freeIt & 1u)
    {
        FMemoryFree(ptr);
    }
    return ptr;
}
