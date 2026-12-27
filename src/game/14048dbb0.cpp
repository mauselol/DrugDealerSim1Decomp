// address: 0x14048dbb0
// name: UDayConditionsLogger_UE::SeekIndex
#include "types/UDayConditionsLogger_UE.h"

int32 UDayConditionsLogger_UE::SeekIndex(float hour)
{
    int32 hourIndex = 0;
    while (hour > 1.0f)
    {
        hour -= 1.0f;
        hourIndex++;
    }
    int32 subIndex = 0;
    while (hour > markupHourStep)
    {
        hour -= markupHourStep;
        subIndex++;
    }
    return hourIndex * markupsPerHour + subIndex;
}
