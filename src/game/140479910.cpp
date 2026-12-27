// address: 0x140479910
// name: ASubstancesAndEffects::GetSubstanceGenericData
// uses: ASubstancesAndEffects::GetSubstanceByIndex = 0x140479610
#include "types/ASubstancesAndEffects.h"
#include "types/AActiveSubstance.h"

float ASubstancesAndEffects::GetSubstanceGenericData(int32 substanceIndex, int32 dataType, float defaultValue)
{
    AActiveSubstance* sub = GetSubstanceByIndex(substanceIndex);
    if (!sub)
    {
        return defaultValue;
    }
    switch (dataType)
    {
    case 1:
        return sub->fullAddictionAchiveIn;
    case 2:
        return sub->fullToleranceAchiveIn;
    case 3:
        return sub->maxToleranceFactor;
    default:
        return defaultValue;
    }
}
