// address: 0x140480700
// name: UAbsorbedSubstanceComp::MergeTakenEffects
// uses: Unknown_14047eec0 = 0x14047eec0
// uses: Unknown_140480330 = 0x140480330
// uses: Unknown_14047f3a0 = 0x14047f3a0
// uses: Unknown_14047ec30 = 0x14047ec30
// uses: Unknown_14047fff0 = 0x14047fff0
#include "types/UAbsorbedSubstanceComp.h"

void Unknown_14047eec0(class UEB_BodyHealth** target, class UEB_BodyHealth* source, class ASubstancesAndEffects* sae, float factor, bool clamp);
void Unknown_140480330(class UEB_Spirit** target, class UEB_Spirit* source, class ASubstancesAndEffects* sae, float factor, bool clamp);
void Unknown_14047f3a0(class UEB_Perception** target, class UEB_Perception* source, class ASubstancesAndEffects* sae, float factor, bool clamp);
void Unknown_14047ec30(class UEB_BrainFunctions** target, class UEB_BrainFunctions* source, class ASubstancesAndEffects* sae, float factor, bool clamp);
void Unknown_14047fff0(class UEB_Physical** target, class UEB_Physical* source, class ASubstancesAndEffects* sae, float factor, bool clamp);

// The parameter names factor and scale are ours; the game only shows two floats.
void UAbsorbedSubstanceComp::MergeTakenEffects(UAbsorbedSubstanceComp* source, ASubstancesAndEffects* sae, float factor, float scale)
{
    float amount = (1.0f - scale) * factor;
    if (amount > 0.0f)
    {
        Unknown_14047eec0(&takenHealth, source->takenHealth, sae, amount, false);
        Unknown_140480330(&takenSpirit, source->takenSpirit, sae, amount, false);
        Unknown_14047f3a0(&takenPerception, source->takenPerception, sae, amount, false);
        Unknown_14047ec30(&takenBrainFuncs, source->takenBrainFuncs, sae, amount, false);
        Unknown_14047fff0(&takenPhysical, source->takenPhysical, sae, amount, false);
    }
}
