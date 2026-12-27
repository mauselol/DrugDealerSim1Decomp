// address: 0x140482790
// name: UWTACFactorsComponent::NeedsReinitialization
#include "types/UWTACFactorsComponent.h"

bool UWTACFactorsComponent::NeedsReinitialization()
{
    return factorFloats.Num < targetFloatsCount;
}
