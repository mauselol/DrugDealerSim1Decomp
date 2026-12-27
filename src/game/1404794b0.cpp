// address: 0x1404794b0
// name: UShiroBlueprint::GetSAE
// uses: UShiroBlueprint::GetSingleton = 0x1404794e0
#include "types/UShiroBlueprint.h"
#include "types/UNextSingleton.h"

ASubstancesAndEffects* UShiroBlueprint::GetSAE()
{
    return GetSingleton()->SAE;
}
