// address: 0x140467e80
// name: ASubstancesAndEffects_DeletingDestructor
// uses: ASubstancesAndEffects_Destructor = 0x140465ef0
// uses: FMemoryFree = 0x1404ec100
#include "core.h"

void ASubstancesAndEffects_Destructor(void* ptr);
void FMemoryFree(void* ptr);

void* ASubstancesAndEffects_DeletingDestructor(void* ptr, uint32 freeIt)
{
    ASubstancesAndEffects_Destructor(ptr);
    if (freeIt & 1u)
    {
        FMemoryFree(ptr);
    }
    return ptr;
}
