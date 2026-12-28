// address: 0x1404931d0
// name: AWorldTimeAndConditions::Tick
// uses: Unknown_1411954d0 = 0x1411954d0
// uses: AWorldTimeAndConditions::Calc = 0x14046a7b0
#include "types/AWorldTimeAndConditions.h"
#include "types/ATimeProfile.h"

void Unknown_1411954d0(AWorldTimeAndConditions* actor, float deltaTime);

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
        // The shared layout types these two as uint32; here they are the time and frames since the last calculation.
        float& timeSinceCalc = reinterpret_cast<float&>(unknown_474);
        timeSinceCalc += deltaTime;
        int32 framesSinceCalc = ++reinterpret_cast<int32&>(unknown_478);
        if (timeSinceCalc >= calculationInterval && framesSinceCalc > minNonCalcFrames)
        {
            calcRunning = true;
            skippedCalcFrames = 0;
        }
    }
}
