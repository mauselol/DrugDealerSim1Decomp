// address: 0x140478560
// name: AWorldTimeAndConditions::GetFromSaveSpace
#include "types/AWorldTimeAndConditions.h"
#include "types/UWTACFactorsComponent.h"

float AWorldTimeAndConditions::GetFromSaveSpace(int32 index)
{
    return currentFactors->factorFloats.Data[index];
}
