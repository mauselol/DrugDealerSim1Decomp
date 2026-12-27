// address: 0x14047b0e0
// name: UShiroBlueprint::GetWTAC
// uses: UShiroBlueprint::GetSingleton = 0x1404794e0
#include "types/UShiroBlueprint.h"
#include "types/UNextSingleton.h"

AWorldTimeAndConditions* UShiroBlueprint::GetWTAC()
{
    return GetSingleton()->WTAC;
}
