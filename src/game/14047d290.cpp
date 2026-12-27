// address: 0x14047d290
// name: UNextSingleton::InnerLoadPerformed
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

static inline void PerformLoad(UNextSingleton* self)
{
    self->ReassignWorld();
    if (!self->loadDoneCalled)
        self->loadDoneCalled = true;

    if (!self->worldAssigned)
    {
        self->ReassignWorld();
        if (!self->worldAssigned)
        {
            self->worldRetryCount++;
            if (self->worldRetryCount < self->maxWorldRetries)
                return;
        }
    }

    self->ResearchWorld();
    if (self->hasWTAC == true)
    {
        self->canSaveDependedInstancesInit = true;
        self->WTAC->Init();
    }
    else
    {
        if (self->requireWTAC == true)
        {
            int32 retries = self->wtacRetryCount + 1;
            self->wtacRetryCount = retries;
            if (retries < self->maxWTACRetries)
                return;
        }
        self->canSaveDependedInstancesInit = true;
    }

    if (self->hasWTAC == true)
        self->WTAC->RecoverDataSnapshot(self->nativeTimeRecover);

    if (self->SAEOperational == true)
        self->SAE->HealthObject->RestoreDataSnapshot();

    self->ReasearchForStaticMeshes();
    self->isLoading = false;
    self->loadPerformed = true;
}

bool UNextSingleton::InnerLoadPerformed()
{
    if (isLoading == true && loadDoneCalled == true && !loadPerformed)
    {
        PerformLoad(this);
        return loadPerformed;
    }
    return loadPerformed;
}
