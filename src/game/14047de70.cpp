// address: 0x14047de70
// name: UNextSingleton::LoadDone
// uses: UNextSingleton::ReassignWorld = 0x1404871b0
// uses: UNextSingleton::ResearchWorld = 0x14048a800
// uses: AWorldTimeAndConditions::Init = 0x14047b400
// uses: AWorldTimeAndConditions::RecoverDataSnapshot = 0x140488030
// uses: AHumanoidActor::RestoreDataSnapshot = 0x14048bd60
// uses: UNextSingleton::ReasearchForStaticMeshes = 0x140485e50
#include "types/UNextSingleton.h"
#include "types/AWorldTimeAndConditions.h"
#include "types/ASubstancesAndEffects.h"
#include "types/AHumanoidActor.h"

void UNextSingleton::LoadDone()
{
    ReassignWorld();
    if (!loadDoneCalled)
        loadDoneCalled = true;

    if (!worldAssigned)
    {
        ReassignWorld();
        if (!worldAssigned)
        {
            worldRetryCount++;
            if (worldRetryCount < maxWorldRetries)
                return;
        }
    }

    ResearchWorld();
    if (hasWTAC == true)
    {
        canSaveDependedInstancesInit = true;
        WTAC->Init();
    }
    else
    {
        if (requireWTAC == true)
        {
            int32 retries = wtacRetryCount + 1;
            wtacRetryCount = retries;
            if (retries < maxWTACRetries)
                return;
        }
        canSaveDependedInstancesInit = true;
    }

    if (hasWTAC == true)
        WTAC->RecoverDataSnapshot(nativeTimeRecover);

    if (SAEOperational == true)
        SAE->HealthObject->RestoreDataSnapshot();

    ReasearchForStaticMeshes();
    isLoading = false;
    loadPerformed = true;
}
