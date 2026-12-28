// address: 0x140479400
// name: AWorldTimeAndConditions::GetRainLogger
#include "types/AWorldTimeAndConditions.h"

class UDayConditionsLogger_UE* AWorldTimeAndConditions::GetRainLogger(int32 index)
{
    return seasonRainDetails.Data[index];
}
