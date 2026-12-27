// address: 0x14047b0c0
// name: UDayConditionsLogger_UE::GetValueByIndex
#include "types/UDayConditionsLogger_UE.h"

float UDayConditionsLogger_UE::GetValueByIndex(int32 index)
{
    return vals.Data[index];
}