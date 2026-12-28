// address: 0x1404950e0
// name: UShiroBlueprint::WeightedArrayRand
// uses: FMemoryFree = 0x1404ec100
// uses: __imp_rand = 0x141ea38b0
#include "types/UShiroBlueprint.h"

extern "C" __declspec(dllimport) int32 rand();
void FMemoryFree(void* ptr);

static inline void FreeValues(TArray<float>& values)
{
    if (values.Data)
        FMemoryFree(values.Data);
}

int32 UShiroBlueprint::WeightedArrayRand(TArray<float>& values)
{
    if (values.Num > 0)
    {
        double randValue = (double)((float)rand() * (1.0f / 32767.0f));
        int32 picked = 0;
        double total = 0.0;
        for (int32 i = 0; i < values.Num; i++)
        {
            total += values.Data[i];
        }
        for (int32 i = 0; i < values.Num; i++)
        {
            randValue -= (double)values.Data[i] / total;
            if (randValue <= 0.0)
            {
                FreeValues(values);
                return picked;
            }
            picked++;
        }
        FreeValues(values);
        return 0;
    }
    FreeValues(values);
    return 0;
}
