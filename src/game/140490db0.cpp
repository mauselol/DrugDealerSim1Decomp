// address: 0x140490db0
// name: UEB_BaseFactors::StoreSelfData
// uses: TArrayFloatResizeGrow = 0x1402468e0
#include "types/UEB_BaseFactors.h"

void TArrayFloatResizeGrow(TArray<float>* arr, int32 oldNum);

static inline void AddFloat(TArray<float>& list, float value)
{
    int32 index = list.Num++;
    if (list.Num > list.Max)
        TArrayFloatResizeGrow(&list, index);
    list.Data[index] = value;
}

void UEB_BaseFactors::StoreSelfData(TArray<float>& data, int32 offset)
{
    int32 num = data.Num;
    int32 needed = saveInnerPropertiesCount + offset;
    if (num < needed)
    {
        uint64 missing = (uint32)(needed - num);
        do
            AddFloat(data, 0.0f);
        while (--missing);
    }

    data.Data[offset] = Strength;
    data.Data[offset + 1] = purity;
    data.Data[offset + 2] = Quality;
    data.Data[offset + 3] = addictiveness;
    data.Data[offset + 4] = toleranceFactor;
    data.Data[offset + 5] = effectsEffectivnessFactor;
    data.Data[offset + 6] = rateAbsorption;
    data.Data[offset + 7] = rateDecomposition;
    data.Data[offset + 8] = rateExcretion;
    data.Data[offset + 9] = junkieHunger;
}
