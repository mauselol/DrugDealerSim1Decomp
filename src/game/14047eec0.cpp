// address: 0x14047eec0
// name: Unknown_14047eec0
// Adds the source health values, scaled by the factor, onto the target.
#include "core.h"
#include "types/ASubstancesAndEffects.h"
#include "types/USDB_BodyHealthComp.h"
#include "types/UEB_BodyHealth.h"
extern "C" float sqrtf(float x);

static inline float Clamp(float value, float minValue, float maxValue)
{
    value = value > minValue ? value : minValue;
    return value < maxValue ? value : maxValue;
}

static inline float MergeValue(float factorDefault, float current, float impact, float minValue, float maxValue,
    float factor, bool clamp)
{
    if (impact == factorDefault)
        return current;
    if (factor > 1.0f)
        factor = sqrtf(sqrtf(factor));
    // NOTE: the game treats unordered comparisons as equal here and in the early return.
    impact = factorDefault != current ? current + impact * factor : factorDefault + impact * factor;
    if (clamp == true)
        impact = Clamp(impact, minValue, maxValue);
    return impact;
}

void Unknown_14047eec0(UEB_BodyHealth** target, UEB_BodyHealth* source, ASubstancesAndEffects* sae, float factor, bool clamp)
{
    (*target)->nervousSystem = MergeValue(sae->FactorDefaults->MainBodyHealth->nervousSystem, (*target)->nervousSystem, source->nervousSystem,
        sae->MinValues->MainBodyHealth->nervousSystem, sae->MaxValues->MainBodyHealth->nervousSystem, factor, clamp);
    (*target)->digestiveSystem = MergeValue(sae->FactorDefaults->MainBodyHealth->digestiveSystem, (*target)->digestiveSystem, source->digestiveSystem,
        sae->MinValues->MainBodyHealth->digestiveSystem, sae->MaxValues->MainBodyHealth->digestiveSystem, factor, clamp);
    (*target)->urinaryTract = MergeValue(sae->FactorDefaults->MainBodyHealth->urinaryTract, (*target)->urinaryTract, source->urinaryTract,
        sae->MinValues->MainBodyHealth->urinaryTract, sae->MaxValues->MainBodyHealth->urinaryTract, factor, clamp);
    (*target)->liver = MergeValue(sae->FactorDefaults->MainBodyHealth->liver, (*target)->liver, source->liver,
        sae->MinValues->MainBodyHealth->liver, sae->MaxValues->MainBodyHealth->liver, factor, clamp);
    (*target)->kidneys = MergeValue(sae->FactorDefaults->MainBodyHealth->kidneys, (*target)->kidneys, source->kidneys,
        sae->MinValues->MainBodyHealth->kidneys, sae->MaxValues->MainBodyHealth->kidneys, factor, clamp);
    (*target)->circulatory = MergeValue(sae->FactorDefaults->MainBodyHealth->circulatory, (*target)->circulatory, source->circulatory,
        sae->MinValues->MainBodyHealth->circulatory, sae->MaxValues->MainBodyHealth->circulatory, factor, clamp);
    (*target)->respiratory = MergeValue(sae->FactorDefaults->MainBodyHealth->respiratory, (*target)->respiratory, source->respiratory,
        sae->MinValues->MainBodyHealth->respiratory, sae->MaxValues->MainBodyHealth->respiratory, factor, clamp);
    (*target)->heart = MergeValue(sae->FactorDefaults->MainBodyHealth->heart, (*target)->heart, source->heart,
        sae->MinValues->MainBodyHealth->heart, sae->MaxValues->MainBodyHealth->heart, factor, clamp);
}
