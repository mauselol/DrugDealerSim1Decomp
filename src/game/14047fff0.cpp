// address: 0x14047fff0
// name: Unknown_14047fff0
#include "core.h"
#include "types/ASubstancesAndEffects.h"
#include "types/USDB_BodyHealthComp.h"
#include "types/UEB_Physical.h"
extern "C" float sqrtf(float x);

static inline float MergeValue(float factorDefault, float current, float source, float minValue, float maxValue,
    float factor, bool clamp)
{
    if (source == factorDefault)
        return current;
    if (factor > 1.0f)
        factor = sqrtf(sqrtf(factor));
    float scaled = source * factor;
    float value;
    // NOTE: the game uses the default as the base when the two compare equal.
    if (factorDefault != current)
        value = current + scaled;
    else
        value = factorDefault + scaled;
    if (clamp == true)
    {
        value = value > minValue ? value : minValue;
        value = value < maxValue ? value : maxValue;
    }
    return value;
}

void Unknown_14047fff0(UEB_Physical** target, UEB_Physical* source, ASubstancesAndEffects* sae, float factor, bool clamp)
{
    (*target)->MovementSpeed = MergeValue(sae->FactorDefaults->Physical->MovementSpeed, (*target)->MovementSpeed, source->MovementSpeed,
        sae->MinValues->Physical->MovementSpeed, sae->MaxValues->Physical->MovementSpeed, factor, clamp);
    (*target)->staminaMultiplier = MergeValue(sae->FactorDefaults->Physical->staminaMultiplier, (*target)->staminaMultiplier, source->staminaMultiplier,
        sae->MinValues->Physical->staminaMultiplier, sae->MaxValues->Physical->staminaMultiplier, factor, clamp);
    (*target)->MovementCoordination = MergeValue(sae->FactorDefaults->Physical->MovementCoordination, (*target)->MovementCoordination, source->MovementCoordination,
        sae->MinValues->Physical->MovementCoordination, sae->MaxValues->Physical->MovementCoordination, factor, clamp);
    (*target)->IrisDisfunction = MergeValue(sae->FactorDefaults->Physical->IrisDisfunction, (*target)->IrisDisfunction, source->IrisDisfunction,
        sae->MinValues->Physical->IrisDisfunction, sae->MaxValues->Physical->IrisDisfunction, factor, clamp);
    (*target)->Seizures = MergeValue(sae->FactorDefaults->Physical->Seizures, (*target)->Seizures, source->Seizures,
        sae->MinValues->Physical->Seizures, sae->MaxValues->Physical->Seizures, factor, clamp);
}
