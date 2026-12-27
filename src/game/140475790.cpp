// address: 0x140475790
// name: UEB_BaseFactors::GetAddictivnessFactor
#include "types/UEB_BaseFactors.h"

float UEB_BaseFactors::GetAddictivnessFactor()
{
    return addictiveness * Strength;
}
