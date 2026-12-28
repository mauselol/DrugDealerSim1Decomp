// address: 0x14047eec0
// name: Unknown_14047eec0
// attempt: 196 of 1205 bytes right, 172 of 241 instructions match
// Adds the source health values, scaled by the factor, onto the target.
#include "core.h"
#include "types/ASubstancesAndEffects.h"
#include "types/USDB_BodyHealthComp.h"
#include "types/UEB_BodyHealth.h"
extern "C" float sqrtf(float x);

static __forceinline float MergeValue(float source, float current, float factorDefault, float minValue, float maxValue,
float factor, bool clamp)
{
    if (source == factorDefault)
        return current;
    float scale;
    scale = factor;
    auto factorValue = 1.0f < factor;
    if (factorValue)
        scale = sqrtf(sqrtf(factor));
    auto currentValue = factorDefault == current;
    float value;
    auto scaleValue = source * scale;
    auto scaleValueValue = (currentValue ? factorDefault : current) + scaleValue;
    value = scaleValueValue;
    if (true == clamp)
    {
        value = value > minValue ? value : minValue;
        value = value < maxValue ? value : maxValue;
    }
    return value;
}

void Unknown_14047eec0(UEB_BodyHealth** target, UEB_BodyHealth* source, ASubstancesAndEffects* sae, float factor, bool clamp)
{
    (*target)->nervousSystem = MergeValue(source->nervousSystem, (*target)->nervousSystem, sae->FactorDefaults->MainBodyHealth->nervousSystem,
    sae->MinValues->MainBodyHealth->nervousSystem, sae->MaxValues->MainBodyHealth->nervousSystem, factor, clamp);
    (*target)->digestiveSystem = MergeValue(source->digestiveSystem, (*target)->digestiveSystem, sae->FactorDefaults->MainBodyHealth->digestiveSystem,
    sae->MinValues->MainBodyHealth->digestiveSystem, sae->MaxValues->MainBodyHealth->digestiveSystem, factor, clamp);
    (*target)->urinaryTract = MergeValue(source->urinaryTract, (*target)->urinaryTract, sae->FactorDefaults->MainBodyHealth->urinaryTract,
    sae->MinValues->MainBodyHealth->urinaryTract, sae->MaxValues->MainBodyHealth->urinaryTract, factor, clamp);
    (*target)->liver = MergeValue(source->liver, (*target)->liver, sae->FactorDefaults->MainBodyHealth->liver,
    sae->MinValues->MainBodyHealth->liver, sae->MaxValues->MainBodyHealth->liver, factor, clamp);
    (*target)->kidneys = MergeValue(source->kidneys, (*target)->kidneys, sae->FactorDefaults->MainBodyHealth->kidneys,
    sae->MinValues->MainBodyHealth->kidneys, sae->MaxValues->MainBodyHealth->kidneys, factor, clamp);
    (*target)->circulatory = MergeValue(source->circulatory, (*target)->circulatory, sae->FactorDefaults->MainBodyHealth->circulatory,
    sae->MinValues->MainBodyHealth->circulatory, sae->MaxValues->MainBodyHealth->circulatory, factor, clamp);
    (*target)->respiratory = MergeValue(source->respiratory, (*target)->respiratory, sae->FactorDefaults->MainBodyHealth->respiratory,
    sae->MinValues->MainBodyHealth->respiratory, sae->MaxValues->MainBodyHealth->respiratory, factor, clamp);
    (*target)->heart = MergeValue(source->heart, (*target)->heart, sae->FactorDefaults->MainBodyHealth->heart,
    sae->MinValues->MainBodyHealth->heart, sae->MaxValues->MainBodyHealth->heart, factor, clamp);
}
