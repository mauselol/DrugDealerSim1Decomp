// address: 0x1404763a0
// name: AWorldTimeAndConditions::GetCloudLogger
#include "types/AWorldTimeAndConditions.h"

class UDayConditionsLogger_UE* AWorldTimeAndConditions::GetCloudLogger(int32 index)
{
    return seasonClouds.Data[index];
}
