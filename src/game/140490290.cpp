// address: 0x140490290
// name: AWorldTimeAndConditions::StoreInSaveSpace
#include "types/AWorldTimeAndConditions.h"
#include "types/UWTACFactorsComponent.h"

void AWorldTimeAndConditions::StoreInSaveSpace(int32 index, float value)
{
    currentFactors->factorFloats.Data[index] = value;
}
