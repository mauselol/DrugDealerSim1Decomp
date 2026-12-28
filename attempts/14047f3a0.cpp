// address: 0x14047f3a0
// name: Unknown_14047f3a0
// attempt: 1955 of 3111 bytes right, 559 of 634 instructions match
#include "core.h"
#include "types/ASubstancesAndEffects.h"
#include "types/USDB_BodyHealthComp.h"
#include "types/UEB_Perception.h"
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

void Unknown_14047f3a0(UEB_Perception** target, UEB_Perception* source, ASubstancesAndEffects* sae, float factor, bool clamp)
{
    (*target)->soundHal = MergeValue(sae->FactorDefaults->Perception->soundHal, (*target)->soundHal, source->soundHal,
        sae->MinValues->Perception->soundHal, sae->MaxValues->Perception->soundHal, factor, clamp);
    (*target)->VoiceHal = MergeValue(sae->FactorDefaults->Perception->VoiceHal, (*target)->VoiceHal, source->VoiceHal,
        sae->MinValues->Perception->VoiceHal, sae->MaxValues->Perception->VoiceHal, factor, clamp);
    (*target)->Scotomas = MergeValue(sae->FactorDefaults->Perception->Scotomas, (*target)->Scotomas, source->Scotomas,
        sae->MinValues->Perception->Scotomas, sae->MaxValues->Perception->Scotomas, factor, clamp);
    (*target)->ColorTrans = MergeValue(sae->FactorDefaults->Perception->ColorTrans, (*target)->ColorTrans, source->ColorTrans,
        sae->MinValues->Perception->ColorTrans, sae->MaxValues->Perception->ColorTrans, factor, clamp);
    (*target)->SizeTrans = MergeValue(sae->FactorDefaults->Perception->SizeTrans, (*target)->SizeTrans, source->SizeTrans,
        sae->MinValues->Perception->SizeTrans, sae->MaxValues->Perception->SizeTrans, factor, clamp);
    (*target)->Contours = MergeValue(sae->FactorDefaults->Perception->Contours, (*target)->Contours, source->Contours,
        sae->MinValues->Perception->Contours, sae->MaxValues->Perception->Contours, factor, clamp);
    (*target)->ImgCreation = MergeValue(sae->FactorDefaults->Perception->ImgCreation, (*target)->ImgCreation, source->ImgCreation,
        sae->MinValues->Perception->ImgCreation, sae->MaxValues->Perception->ImgCreation, factor, clamp);
    (*target)->SelfHearthHear = MergeValue(sae->FactorDefaults->Perception->SelfHearthHear, (*target)->SelfHearthHear, source->SelfHearthHear,
        sae->MinValues->Perception->SelfHearthHear, sae->MaxValues->Perception->SelfHearthHear, factor, clamp);
    (*target)->TimeMultiplier = MergeValue(sae->FactorDefaults->Perception->TimeMultiplier, (*target)->TimeMultiplier, source->TimeMultiplier,
        sae->MinValues->Perception->TimeMultiplier, sae->MaxValues->Perception->TimeMultiplier, factor, clamp);
    (*target)->FOVMultiplier = MergeValue(sae->FactorDefaults->Perception->FOVMultiplier, (*target)->FOVMultiplier, source->FOVMultiplier,
        sae->MinValues->Perception->FOVMultiplier, sae->MaxValues->Perception->FOVMultiplier, factor, clamp);
    (*target)->THC = MergeValue(sae->FactorDefaults->Perception->THC, (*target)->THC, source->THC,
        sae->MinValues->Perception->THC, sae->MaxValues->Perception->THC, factor, clamp);
    (*target)->THCSativa = MergeValue(sae->FactorDefaults->Perception->THCSativa, (*target)->THCSativa, source->THCSativa,
        sae->MinValues->Perception->THCSativa, sae->MaxValues->Perception->THCSativa, factor, clamp);
    (*target)->Amfetamina = MergeValue(sae->FactorDefaults->Perception->Amfetamina, (*target)->Amfetamina, source->Amfetamina,
        sae->MinValues->Perception->Amfetamina, sae->MaxValues->Perception->Amfetamina, factor, clamp);
    (*target)->Metaamfetamina = MergeValue(sae->FactorDefaults->Perception->Metaamfetamina, (*target)->Metaamfetamina, source->Metaamfetamina,
        sae->MinValues->Perception->Metaamfetamina, sae->MaxValues->Perception->Metaamfetamina, factor, clamp);
    (*target)->MDMA = MergeValue(sae->FactorDefaults->Perception->MDMA, (*target)->MDMA, source->MDMA,
        sae->MinValues->Perception->MDMA, sae->MaxValues->Perception->MDMA, factor, clamp);
    (*target)->Ergolina = MergeValue(sae->FactorDefaults->Perception->Ergolina, (*target)->Ergolina, source->Ergolina,
        sae->MinValues->Perception->Ergolina, sae->MaxValues->Perception->Ergolina, factor, clamp);
    (*target)->Tryptamina = MergeValue(sae->FactorDefaults->Perception->Tryptamina, (*target)->Tryptamina, source->Tryptamina,
        sae->MinValues->Perception->Tryptamina, sae->MaxValues->Perception->Tryptamina, factor, clamp);
    (*target)->Psylocybina = MergeValue(sae->FactorDefaults->Perception->Psylocybina, (*target)->Psylocybina, source->Psylocybina,
        sae->MinValues->Perception->Psylocybina, sae->MaxValues->Perception->Psylocybina, factor, clamp);
    (*target)->Alkaloid = MergeValue(sae->FactorDefaults->Perception->Alkaloid, (*target)->Alkaloid, source->Alkaloid,
        sae->MinValues->Perception->Alkaloid, sae->MaxValues->Perception->Alkaloid, factor, clamp);
    (*target)->Diamorfina = MergeValue(sae->FactorDefaults->Perception->Diamorfina, (*target)->Diamorfina, source->Diamorfina,
        sae->MinValues->Perception->Diamorfina, sae->MaxValues->Perception->Diamorfina, factor, clamp);
    (*target)->Piperydyna = MergeValue(sae->FactorDefaults->Perception->Piperydyna, (*target)->Piperydyna, source->Piperydyna,
        sae->MinValues->Perception->Piperydyna, sae->MaxValues->Perception->Piperydyna, factor, clamp);
}
