// address: 0x14048e3e0
// name: AWorldTimeAndConditions::SetTimeMulptiplier
#include "types/AWorldTimeAndConditions.h"
#include "types/ATimeProfile.h"

void AWorldTimeAndConditions::SetTimeMulptiplier(float multiplier, float transitionTime)
{
    ATimeProfile* timeProfile = timeProfileInstance;
    if (transitionTime > 0.0f)
    {
        float end = timeProfile->timeMultiplierTransitionTime;
        timeProfile->timeMultiplierTransitionStartTime = end;
        end += transitionTime;
        timeProfile->timeMultiplierTransitionTo = multiplier;
        timeProfile->timeMultiplierTransitionFrom = timeProfile->iTimeMultiplier;
        timeProfile->timeMultiplierTransitionActive = true;
        timeProfile->timeMultiplierTransitionTime = end;
        timeProfile->timeMultiplierTransitionEndTime = end;
    }
    else
    {
        timeProfile->iTimeMultiplier = multiplier;
    }
    ultraSkyInited = false;
}
