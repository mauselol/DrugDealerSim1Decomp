// address: 0x140499330
// name: ATimeProfile::setTimeMultiplier
#include "types/ATimeProfile.h"

void ATimeProfile::setTimeMultiplier(float NewMultiplier, float TransitionTime)
{
    if (TransitionTime > 0.0f)
    {
        float StartTime = TransitionTimeAccumulator;
        TransitionTimeStart = StartTime;
        StartTime += TransitionTime;
        TransitionTargetMultiplier = NewMultiplier;
        TransitionStartMultiplier = iTimeMultiplier;
        bTimeMultiplierTransition = true;
        TransitionTimeAccumulator = StartTime;
        TransitionTimeEnd = StartTime;
    }
    else
    {
        iTimeMultiplier = NewMultiplier;
    }
}
