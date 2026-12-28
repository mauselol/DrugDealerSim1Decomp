// address: 0x14048cff0
// name: UEB_Perception::RestoreFromData
// uses: FMemoryFree = 0x1404ec100
#include "types/UEB_Perception.h"

void FMemoryFree(void* ptr);

void UEB_Perception::RestoreFromData(TArray<float>& data, int32 index)
{
    int32 start = saveInnerPropertiesCount + index;
    if (data.Num >= start)
    {
        soundHal = data.Data[index];
        VoiceHal = data.Data[index + 1];
        Scotomas = data.Data[index + 2];
        ColorTrans = data.Data[index + 3];
        SizeTrans = data.Data[index + 4];
        Contours = data.Data[index + 5];
        ImgCreation = data.Data[index + 6];
        SelfHearthHear = data.Data[index + 7];
        TimeMultiplier = data.Data[index + 8];
        FOVMultiplier = data.Data[index + 9];
        THC = data.Data[index + 10];
        THCSativa = data.Data[index + 11];
        Amfetamina = data.Data[index + 12];
        Metaamfetamina = data.Data[index + 13];
        MDMA = data.Data[index + 14];
        Ergolina = data.Data[index + 15];
        Tryptamina = data.Data[index + 16];
        Psylocybina = data.Data[index + 17];
        Alkaloid = data.Data[index + 18];
        Diamorfina = data.Data[index + 19];
        Piperydyna = data.Data[index + 20];
    }
    if (data.Data)
    {
        FMemoryFree(data.Data);
    }
}
