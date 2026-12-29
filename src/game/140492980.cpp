// address: 0x140492980
// name: ATimeProfile::Tick
// uses: Unknown_1411954d0 = 0x1411954d0
// uses: ATimeProfile::NormalizeTime = 0x1404999d0
// uses: Lerp = 0x140495e80
#include "types/ATimeProfile.h"

void Unknown_1411954d0(void* actor, float deltaSeconds);
float Lerp(float from, float to, float amount);

void ATimeProfile::Tick(float deltaSeconds)
{
    Unknown_1411954d0(this, deltaSeconds);
    TransitionTimeAccumulator += deltaSeconds;
    iSec += deltaSeconds * iTimeMultiplier;
    NormalizeTime();
    if (bTimeMultiplierTransition == true)
    {
        if (TransitionTimeAccumulator > TransitionTimeStart)
        {
            float target = TransitionTargetMultiplier;
            if (TransitionTimeAccumulator >= TransitionTimeEnd)
            {
                iTimeMultiplier = target;
                bTimeMultiplierTransition = false;
                TransitionTimeStart = 0.0f;
                TransitionTimeEnd = 0.0f;
                TransitionStartMultiplier = 0.0f;
                TransitionTargetMultiplier = 0.0f;
                return;
            }
            iTimeMultiplier = Lerp(TransitionStartMultiplier, target,
                (TransitionTimeAccumulator - TransitionTimeStart) / (TransitionTimeEnd - TransitionTimeStart));
            return;
        }
        iTimeMultiplier = TransitionStartMultiplier;
    }
}
