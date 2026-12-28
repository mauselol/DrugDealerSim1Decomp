// address: 0x14048d1d0
// name: UEB_Spirit::RestoreFromData
// uses: FMemoryFree = 0x1404ec100
#include "types/UEB_Spirit.h"

void FMemoryFree(void* ptr);

void UEB_Spirit::RestoreFromData(TArray<float>& data, int32 index)
{
    if (data.Num >= saveInnerPropertiesCount + index)
    {
        Afraid = data.Data[index];
        Agrresive = data.Data[index + 1];
        Sad = data.Data[index + 2];
        Happy = data.Data[index + 3];
        Calm = data.Data[index + 4];
        Enraged = data.Data[index + 5];
    }
    // The game takes the array by value and destroys it here.
    if (data.Data)
        FMemoryFree(data.Data);
}
