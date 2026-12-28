// address: 0x14047ec30
// name: Unknown_14047ec30
// attempt: 136 of 650 bytes right, 98 of 132 instructions match
// Adds the source brain function values, scaled by the factor, onto the target.
#include "core.h"
#include "types/ASubstancesAndEffects.h"
#include "types/USDB_BodyHealthComp.h"
#include "types/UEB_BrainFunctions.h"
extern "C" float sqrtf(float x);

static inline float MergeValue(float source, float current, float factorDefault, float minValue, float maxValue,
float factor, bool clamp)
{
    float value;
    auto factorDefaultValue = source != factorDefault;
    value = current;
    if (factorDefaultValue)
    {
        float scale = factor;
        if (factor > 1.0f)
            scale = sqrtf(sqrtf(factor));
        source *= scale;
        if (factorDefault != value)
            factorDefault = value;
        value = source + factorDefault;
        if (clamp == true)
        {
            value = value > minValue ? value : minValue;
            value = value < maxValue ? value : maxValue;
        }
    }
    return value;
}

void Unknown_14047ec30(UEB_BrainFunctions** target, UEB_BrainFunctions* source, ASubstancesAndEffects* sae, float factor, bool clamp)
{
    (*target)->Mathematics = MergeValue(source->Mathematics, (*target)->Mathematics, sae->FactorDefaults->brainFuncs->Mathematics,
    sae->MinValues->brainFuncs->Mathematics, sae->MaxValues->brainFuncs->Mathematics, factor, clamp);
    (*target)->Navigation = MergeValue(source->Navigation, (*target)->Navigation, sae->FactorDefaults->brainFuncs->Navigation,
    sae->MinValues->brainFuncs->Navigation, sae->MaxValues->brainFuncs->Navigation, factor, clamp);
    (*target)->Observation = MergeValue(source->Observation, (*target)->Observation, sae->FactorDefaults->brainFuncs->Observation,
    sae->MinValues->brainFuncs->Observation, sae->MaxValues->brainFuncs->Observation, factor, clamp);
    (*target)->Communication = MergeValue(source->Communication, (*target)->Communication, sae->FactorDefaults->brainFuncs->Communication,
    sae->MinValues->brainFuncs->Communication, sae->MaxValues->brainFuncs->Communication, factor, clamp);
}
