// address: 0x140476370
// name: AWorldTimeAndConditions::GetCalcSunDistFactor
#include "types/AWorldTimeAndConditions.h"

float AWorldTimeAndConditions::GetCalcSunDistFactor(float value)
{
    return value * value * value;
}
