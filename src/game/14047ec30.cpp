// address: 0x14047ec30
// name: Unknown_14047ec30
#include "core.h"
#include "types/ASubstancesAndEffects.h"
#include "types/USDB_BodyHealthComp.h"
#include "types/UEB_BrainFunctions.h"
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

void Unknown_14047ec30(UEB_BrainFunctions** target, UEB_BrainFunctions* source, ASubstancesAndEffects* sae, float factor, bool clamp)
{
    (*target)->Mathematics = MergeValue(sae->FactorDefaults->brainFuncs->Mathematics, (*target)->Mathematics, source->Mathematics,
        sae->MinValues->brainFuncs->Mathematics, sae->MaxValues->brainFuncs->Mathematics, factor, clamp);
    (*target)->Navigation = MergeValue(sae->FactorDefaults->brainFuncs->Navigation, (*target)->Navigation, source->Navigation,
        sae->MinValues->brainFuncs->Navigation, sae->MaxValues->brainFuncs->Navigation, factor, clamp);
    (*target)->Observation = MergeValue(sae->FactorDefaults->brainFuncs->Observation, (*target)->Observation, source->Observation,
        sae->MinValues->brainFuncs->Observation, sae->MaxValues->brainFuncs->Observation, factor, clamp);
    (*target)->Communication = MergeValue(sae->FactorDefaults->brainFuncs->Communication, (*target)->Communication, source->Communication,
        sae->MinValues->brainFuncs->Communication, sae->MaxValues->brainFuncs->Communication, factor, clamp);
}
