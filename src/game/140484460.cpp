// address: 0x140484460
// name: UNextSingleton::PrepareInstancesForSaveEvent
// uses: AHumanoidActor::SaveDataSnapshot = 0x14048d250
// uses: AWorldTimeAndConditions::SaveDataSnapshot = 0x14048d630
#include "types/UNextSingleton.h"
#include "types/ASubstancesAndEffects.h"
#include "types/AHumanoidActor.h"
#include "types/AWorldTimeAndConditions.h"

void UNextSingleton::PrepareInstancesForSaveEvent()
{
    if (SAEOperational == true)
        SAE->HealthObject->SaveDataSnapshot();
    if (hasWTAC == true)
        WTAC->SaveDataSnapshot();
}
