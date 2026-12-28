// address: 0x140480330
// name: Unknown_140480330
#include "core.h"
#include "types/ASubstancesAndEffects.h"
#include "types/USDB_BodyHealthComp.h"
#include "types/UEB_Spirit.h"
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
        value = value < minValue ? minValue : value;
        value = value < maxValue ? value : maxValue;
    }
    return value;
}

void Unknown_140480330(UEB_Spirit** target, UEB_Spirit* source, ASubstancesAndEffects* sae, float factor, bool clamp)
{
    (*target)->Afraid = MergeValue(sae->FactorDefaults->Spirit->Afraid, (*target)->Afraid, source->Afraid,
        sae->MinValues->Spirit->Afraid, sae->MaxValues->Spirit->Afraid, factor, clamp);
    (*target)->Agrresive = MergeValue(sae->FactorDefaults->Spirit->Agrresive, (*target)->Agrresive, source->Agrresive,
        sae->MinValues->Spirit->Agrresive, sae->MaxValues->Spirit->Agrresive, factor, clamp);
    (*target)->Sad = MergeValue(sae->FactorDefaults->Spirit->Sad, (*target)->Sad, source->Sad,
        sae->MinValues->Spirit->Sad, sae->MaxValues->Spirit->Sad, factor, clamp);
    (*target)->Happy = MergeValue(sae->FactorDefaults->Spirit->Happy, (*target)->Happy, source->Happy,
        sae->MinValues->Spirit->Happy, sae->MaxValues->Spirit->Happy, factor, clamp);
    (*target)->Calm = MergeValue(sae->FactorDefaults->Spirit->Calm, (*target)->Calm, source->Calm,
        sae->MinValues->Spirit->Calm, sae->MaxValues->Spirit->Calm, factor, clamp);
    (*target)->Enraged = MergeValue(sae->FactorDefaults->Spirit->Enraged, (*target)->Enraged, source->Enraged,
        sae->MinValues->Spirit->Enraged, sae->MaxValues->Spirit->Enraged, factor, clamp);
}
