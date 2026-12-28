// address: 0x1404774a0
// name: AWorldTimeAndConditions::GetCurrentMoonPhase
// uses: Unknown_141e3e440 = 0x141e3e440
// uses: ATimeProfile::dayFloatResult = 0x140495e10
#include "types/AWorldTimeAndConditions.h"
#include "types/ATimeProfile.h"

float Unknown_141e3e440(float a, float b);

float AWorldTimeAndConditions::GetCurrentMoonPhase()
{
    if (timeProfileInstance != 0)
    {
        float day = timeProfileInstance->dayFloatResult();
        return Unknown_141e3e440(day, moonPhaseLength);
    }
    return Unknown_141e3e440(0.0f, moonPhaseLength);
}
