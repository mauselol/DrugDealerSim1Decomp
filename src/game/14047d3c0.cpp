// address: 0x14047d3c0
// name: AWorldTimeAndConditions::IsAfterNoon
// uses: ATimeProfile::dayFloatResult = 0x140495e10
// uses: AWorldTimeAndConditions::GetCurrentFloatHour = 0x1404771c0
#include "types/AWorldTimeAndConditions.h"
#include "types/ATimeProfile.h"
#include "types/UCepWeatherComponent.h"

bool AWorldTimeAndConditions::IsAfterNoon()
{
    if (timeProfileInstance)
        timeProfileInstance->dayFloatResult();
    UCepWeatherComponent* weather = weatherProfileInstance;
    int32 dayIndex;
    if (weather->currentTimeInstance) {
        float day = (float)weather->currentTimeInstance->iDay;
        float yearLen = (float)weather->yearDaysLen;
        while (day >= yearLen) {
            day -= yearLen;
        }
        dayIndex = (int32)day;
    } else {
        dayIndex = 0;
    }
    float hour = GetCurrentFloatHour();
    float noon = weather->sunDataNoons.Data[dayIndex];
    // The equality test changes no result, but without it the game's separate load of noon does not come out.
    return !(hour < noon) || hour == noon;
}
