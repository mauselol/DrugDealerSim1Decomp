// address: 0x14046dba0
// name: UWTACFactorsComponent::CanRecover
#include "types/UWTACFactorsComponent.h"

bool UWTACFactorsComponent::CanRecover()
{
    return factorFloats.Num != 0;
}
