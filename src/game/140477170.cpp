// address: 0x140477170
// name: ATriggeredDrugEffect::GetCurrentDayTime
// uses: ATimeProfile::dayFloatResult = 0x140495e10
// uses: gNextSingleton = 0x142dab208
#include "types/ATriggeredDrugEffect.h"
#include "types/ATimeProfile.h"
#include "types/UNextSingleton.h"
#include "types/AWorldTimeAndConditions.h"

extern UNextSingleton* gNextSingleton;

float ATriggeredDrugEffect::GetCurrentDayTime()
{
    if (gNextSingleton->worldAssigned == 1 && gNextSingleton->WTAC && gNextSingleton->WTAC->timeProfileInstance)
        return gNextSingleton->WTAC->timeProfileInstance->dayFloatResult();
    return 0.0f;
}
