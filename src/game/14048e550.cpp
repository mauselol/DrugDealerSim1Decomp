// address: 0x14048e550
// name: UDayConditionsLogger_UE::SetValueByHour
// uses: UDayConditionsLogger_UE::SetValueByIndex = 0x14048e5b0
#include "types/UDayConditionsLogger_UE.h"

void UDayConditionsLogger_UE::SetValueByHour(float hour, float value)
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
    int32 index = hourIndex * markupsPerHour + subIndex;
    if (index < 0 || index > 71)
    {
        ttIndex = (float)index;
    }
    SetValueByIndex(index, value);
}
