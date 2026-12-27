// address: 0x1404950c0
// name: UNextSingleton::WTACStoreInSaveSpace
// uses: AWorldTimeAndConditions::SaveDataSnapshot = 0x14048d630
#include "types/UNextSingleton.h"
#include "types/AWorldTimeAndConditions.h"

void UNextSingleton::WTACStoreInSaveSpace()
{
    if (hasWTAC == true)
        WTAC->SaveDataSnapshot();
}
