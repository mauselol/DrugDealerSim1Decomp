// address: 0x140479b30
// name: AWorldTimeAndConditions::GetSunLigthPower
// uses: AWorldTimeAndConditions::GetCurrentCloudsLevel = 0x140476d00
#include "types/AWorldTimeAndConditions.h"
#include "types/AAstralProfile.h"

float AWorldTimeAndConditions::GetSunLigthPower()
{
    if (!sunBaseInstance) {
        return 200000.0f;
    }
    float sun = 1.0f - GetCurrentCloudsLevel();
    if (sun < 0.01f) {
        sun = 0.01f;
    }
    return sun * sunBaseInstance->ligthPower;
}
