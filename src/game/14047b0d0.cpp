// address: 0x14047b0d0
// name: UDayConditionsLogger_UE::GetValuesLength
#include "types/UDayConditionsLogger_UE.h"

int32 UDayConditionsLogger_UE::GetValuesLength()
{
    return markupsPerHour * hoursCount;
}
