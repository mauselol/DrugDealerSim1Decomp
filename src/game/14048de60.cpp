// address: 0x14048de60
// name: UWTACFactorsComponent::SetFactorFloatData
#include "types/UWTACFactorsComponent.h"

void UWTACFactorsComponent::SetFactorFloatData(int32 index, float value)
{
    factorFloats.Data[index] = value;
}
