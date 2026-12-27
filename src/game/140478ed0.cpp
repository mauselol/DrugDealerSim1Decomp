// address: 0x140478ed0
// name: UDayConditionsLogger_UE::GetNextIndex
#include "types/UDayConditionsLogger_UE.h"

int32 UDayConditionsLogger_UE::GetNextIndex(int32 index, int32 step)
{
    if (step == 0)
        step = 1;

    int32 length = markupsPerHour * hoursCount;
    int32 next = index + step;
    if (step > 0)
    {
        while (next >= length)
            next -= length;
    }
    else
    {
        while (next < 0)
            next += length;
    }
    return next;
}
