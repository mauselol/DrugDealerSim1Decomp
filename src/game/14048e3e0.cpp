// address: 0x14048e3e0
// name: AWorldTimeAndConditions::SetTimeMulptiplier
#include "types/AWorldTimeAndConditions.h"
#include "types/ATimeProfile.h"

void AWorldTimeAndConditions::SetTimeMulptiplier(float multiplier, float transitionTime)
{
    ATimeProfile* timeProfile = timeProfileInstance;
    if (transitionTime > 0.0f)
    {
        float end = timeProfile->TransitionTimeAccumulator;
        timeProfile->TransitionTimeStart = end;
        end += transitionTime;
        timeProfile->TransitionTargetMultiplier = multiplier;
        timeProfile->TransitionStartMultiplier = timeProfile->iTimeMultiplier;
        timeProfile->bTimeMultiplierTransition = true;
        timeProfile->TransitionTimeAccumulator = end;
        timeProfile->TransitionTimeEnd = end;
    }
    else
    {
        timeProfile->iTimeMultiplier = multiplier;
    }
    ultraSkyInited = false;
}
