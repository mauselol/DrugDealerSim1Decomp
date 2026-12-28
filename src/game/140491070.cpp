// address: 0x140491070
// name: UEB_Perception::StoreSelfData
// uses: TArrayFloatResizeGrow = 0x1402468e0
#include "types/UEB_Perception.h"

void TArrayFloatResizeGrow(TArray<float>* arr, int32 oldNum);

static inline void AddFloat(TArray<float>& list, float value)
{
    int32 index = list.Num++;
    if (list.Num > list.Max)
        TArrayFloatResizeGrow(&list, index);
    list.Data[index] = value;
}

void UEB_Perception::StoreSelfData(TArray<float>& data, int32 offset)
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

    data.Data[offset] = soundHal;
    data.Data[offset + 1] = VoiceHal;
    data.Data[offset + 2] = Scotomas;
    data.Data[offset + 3] = ColorTrans;
    data.Data[offset + 4] = SizeTrans;
    data.Data[offset + 5] = Contours;
    data.Data[offset + 6] = ImgCreation;
    data.Data[offset + 7] = SelfHearthHear;
    data.Data[offset + 8] = TimeMultiplier;
    data.Data[offset + 9] = FOVMultiplier;
    data.Data[offset + 10] = THC;
    data.Data[offset + 11] = THCSativa;
    data.Data[offset + 12] = Amfetamina;
    data.Data[offset + 13] = Metaamfetamina;
    data.Data[offset + 14] = MDMA;
    data.Data[offset + 15] = Ergolina;
    data.Data[offset + 16] = Tryptamina;
    data.Data[offset + 17] = Psylocybina;
    data.Data[offset + 18] = Alkaloid;
    data.Data[offset + 19] = Diamorfina;
    data.Data[offset + 20] = Piperydyna;
}
