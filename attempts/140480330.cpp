// address: 0x140480330
// name: Unknown_140480330
// attempt: 151 of 938 bytes right, 85 of 190 instructions match
// The name is ours, from another solved file, not the game's.

#include "types/ASubstancesAndEffects.h"
#include "types/UEB_Spirit.h"
#include "types/USDB_BodyHealthComp.h"

extern "C" float sqrtf(float);

static inline float MergeValue(float current, float source, float defaultValue, const float& minValue, const float& maxValue,
float factor, bool clamp)
{
    float scale = factor;
    if (source != defaultValue) {
        if (factor > 1.0f)
            scale = sqrtf(sqrtf(factor));
        source *= scale;
        if (defaultValue != current)
            defaultValue = current;
        auto defaultValueValue = source + defaultValue;
        current = defaultValueValue;
        if (clamp == true) {
            current = current > minValue ? current : minValue;
            current = current < maxValue ? current : maxValue;
        }
    }
    return current;
}

void Unknown_140480330(UEB_Spirit** target, UEB_Spirit* source, ASubstancesAndEffects* sae, float factor, bool clamp)
{
    (*target)->Afraid = MergeValue((*target)->Afraid, source->Afraid, sae->FactorDefaults->Spirit->Afraid, sae->MinValues->Spirit->Afraid,
    sae->MaxValues->Spirit->Afraid, factor, clamp);
    (*target)->Agrresive = MergeValue((*target)->Agrresive, source->Agrresive, sae->FactorDefaults->Spirit->Agrresive, sae->MinValues->Spirit->Agrresive,
    sae->MaxValues->Spirit->Agrresive, factor, clamp);
    (*target)->Sad = MergeValue((*target)->Sad, source->Sad, sae->FactorDefaults->Spirit->Sad, sae->MinValues->Spirit->Sad,
    sae->MaxValues->Spirit->Sad, factor, clamp);
    auto maxValuesValue = sae->MaxValues;
    (*target)->Happy = MergeValue((*target)->Happy, source->Happy, sae->FactorDefaults->Spirit->Happy, sae->MinValues->Spirit->Happy,
    sae->MaxValues->Spirit->Happy, factor, clamp);
    (*target)->Calm = MergeValue((*target)->Calm, source->Calm, sae->FactorDefaults->Spirit->Calm, sae->MinValues->Spirit->Calm,
    sae->MaxValues->Spirit->Calm, factor, clamp);
    (*target)->Enraged = MergeValue((*target)->Enraged, source->Enraged, sae->FactorDefaults->Spirit->Enraged, sae->MinValues->Spirit->Enraged,
    sae->MaxValues->Spirit->Enraged, factor, clamp);
}
