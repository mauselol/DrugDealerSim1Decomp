// address: 0x1404806e0
// name: UAbsorbedSubstanceComp::MergeSpiritImpact
// uses: Unknown_140480330 = 0x140480330
#include "types/UAbsorbedSubstanceComp.h"

void Unknown_140480330(class UEB_Spirit** target, class UEB_Spirit* source, class ASubstancesAndEffects* sae, float factor, bool clamp);

void UAbsorbedSubstanceComp::MergeSpiritImpact(UEB_Spirit* source, ASubstancesAndEffects* sae, float factor)
{
    Unknown_140480330(&takenSpirit, source, sae, factor, false);
}
