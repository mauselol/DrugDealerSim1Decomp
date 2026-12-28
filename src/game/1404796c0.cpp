// address: 0x1404796c0
// name: ASubstancesAndEffects::GetSubstanceEffects
// The name is taken from execGetSubstanceEffects, which calls this.
// uses: ASubstancesAndEffects::GetTriggeredEffectsByIndex = 0x1404796d0
#include "types/ASubstancesAndEffects.h"
#include "types/AActiveSubstance.h"

void ASubstancesAndEffects::GetSubstanceEffects(AActiveSubstance* substance, FTriggeredEffectSet& effects)
{
    GetTriggeredEffectsByIndex(substance->innerIndex, effects);
}
