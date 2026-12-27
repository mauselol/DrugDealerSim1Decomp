// address: 0x140485e30
// name: UNextSingleton::ReInitWTAC
// uses: AWorldTimeAndConditions::Init = 0x14047b400
#include "types/UNextSingleton.h"
#include "types/AWorldTimeAndConditions.h"

void UNextSingleton::ReInitWTAC()
{
    if (hasWTAC == true)
        WTAC->Init();
}
