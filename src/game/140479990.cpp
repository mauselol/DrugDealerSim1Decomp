// address: 0x140479990
// name: UDayConditionsLogger_UE::GetSum
#include "types/UDayConditionsLogger_UE.h"

float UDayConditionsLogger_UE::GetSum(int32 index)
{
    float sum = 0.0f;
    if (index >= 0)
    {
        for (int32 i = 0; i <= index; i++)
        {
            sum += vals.Data[i];
        }
    }
    else
    {
        int32 count = hoursCount * markupsPerHour;
        for (int32 i = 0; i < count; i++)
        {
            sum += vals.Data[i];
        }
    }
    return sum;
}
