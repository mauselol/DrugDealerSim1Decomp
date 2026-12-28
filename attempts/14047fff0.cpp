// address: 0x14047fff0
// name: Unknown_14047fff0
// attempt: 94 of 794 bytes right, 61 of 161 instructions match
// The name is ours, from another solved file, not the game's.
// Adds the source physical values, scaled by the factor, onto the target.
#include "core.h"
#include "types/ASubstancesAndEffects.h"
#include "types/USDB_BodyHealthComp.h"
#include "types/UEB_Physical.h"
extern "C" float sqrtf(float x);

static inline float MergeValue(float source, float current, float factorDefault, const float& minValue,
    const float& maxValue, float factor, bool clamp)
{
    float value = current;
    float scale = factor;
    if (source != factorDefault)
    {
        if (factor > 1.0f)
            scale = sqrtf(sqrtf(factor));
        source *= scale;
        float base = factorDefault;
        if (base != value)
            base = value;
        source += base;
        value = source;
        if (clamp == true)
        {
            float low = value < minValue ? minValue : value;
            value = low < maxValue ? low : maxValue;
        }
    }
    return value;
}

void Unknown_14047fff0(UEB_Physical** target, UEB_Physical* source, ASubstancesAndEffects* sae, float factor, bool clamp)
{
    (*target)->MovementSpeed = MergeValue(source->MovementSpeed, (*target)->MovementSpeed, sae->FactorDefaults->Physical->MovementSpeed,
        sae->MinValues->Physical->MovementSpeed, sae->MaxValues->Physical->MovementSpeed, factor, clamp);
    (*target)->staminaMultiplier = MergeValue(source->staminaMultiplier, (*target)->staminaMultiplier, sae->FactorDefaults->Physical->staminaMultiplier,
        sae->MinValues->Physical->staminaMultiplier, sae->MaxValues->Physical->staminaMultiplier, factor, clamp);
    (*target)->MovementCoordination = MergeValue(source->MovementCoordination, (*target)->MovementCoordination, sae->FactorDefaults->Physical->MovementCoordination,
        sae->MinValues->Physical->MovementCoordination, sae->MaxValues->Physical->MovementCoordination, factor, clamp);
    (*target)->IrisDisfunction = MergeValue(source->IrisDisfunction, (*target)->IrisDisfunction, sae->FactorDefaults->Physical->IrisDisfunction,
        sae->MinValues->Physical->IrisDisfunction, sae->MaxValues->Physical->IrisDisfunction, factor, clamp);
    (*target)->Seizures = MergeValue(source->Seizures, (*target)->Seizures, sae->FactorDefaults->Physical->Seizures,
        sae->MinValues->Physical->Seizures, sae->MaxValues->Physical->Seizures, factor, clamp);
}
