// address: 0x1404931d0
// name: AWorldTimeAndConditions::Tick
// uses: Unknown_1411954d0 = 0x1411954d0
// uses: AWorldTimeAndConditions::Calc = 0x14046a7b0
#include "types/AWorldTimeAndConditions.h"
#include "types/ATimeProfile.h"

void Unknown_1411954d0(void* actor, float deltaTime);

void AWorldTimeAndConditions::Tick(float deltaTime)
{
    Unknown_1411954d0(this, deltaTime);
    if (initiationState != true)
        return;

    timeProfileInstance->instanceTime += deltaTime;
    if (calcRunning == true)
    {
        if (innerCalcFrameSkip >= ++skippedCalcFrames)
        {
            Calc();
            skippedCalcFrames = 0;
        }
    }
    else
    {
        unknown_474 += deltaTime;
        int32 framesSinceCalc = ++unknown_478;
        if (unknown_474 >= calculationInterval && framesSinceCalc > minNonCalcFrames)
        {
            calcRunning = true;
            skippedCalcFrames = 0;
        }
    }
}
