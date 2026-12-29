// address: 0x14047eec0
// name: Unknown_14047eec0
// attempt: 1196 of 1205 bytes right, 232 of 241 instructions match
// Adds the source health values, scaled by the factor, onto the target.
#include "core.h"
#include "types/ASubstancesAndEffects.h"
#include "types/USDB_BodyHealthComp.h"
#include "types/UEB_BodyHealth.h"
extern "C" float sqrtf(float x);

static inline float MergeValue(float factorDefault, float current, float source, float minValue, float maxValue,
    float factor, bool clamp)
{
    if (source == factorDefault)
        return current;
    if (factor > 1.0f)
        factor = sqrtf(sqrtf(factor));
    float scaled = source * factor;
    // NOTE: the game uses the default as the base when the two compare equal.
    float value = (factorDefault == current ? factorDefault : current) + scaled;
    if (clamp == true)
    {
        value = value > minValue ? value : minValue;
        value = value < maxValue ? value : maxValue;
    }
    return value;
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
