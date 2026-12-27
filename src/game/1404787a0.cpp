// address: 0x1404787a0
// name: AWorldTimeAndConditions::GetHeatLogger
#include "types/AWorldTimeAndConditions.h"

class UDayConditionsLogger_UE* AWorldTimeAndConditions::GetHeatLogger(int32 index)
{
    // As in the game: the heat getter reads the fog list, and GetFogLogger reads the heat list.
    return seasonFogLevels.Data[index];
}
