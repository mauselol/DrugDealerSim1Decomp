// address: 0x140478550
// name: AWorldTimeAndConditions::GetFogLogger
#include "types/AWorldTimeAndConditions.h"

class UDayConditionsLogger_UE* AWorldTimeAndConditions::GetFogLogger(int32 index)
{
    return seasonHeatProfile.Data[index]; // the game reads the list our header calls seasonHeatProfile; the two getters were mixed up
}
