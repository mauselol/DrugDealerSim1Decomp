// address: 0x14048cf90
// name: UEB_BrainFunctions::RestoreFromData
// uses: FMemoryFree = 0x1404ec100
#include "types/UEB_BrainFunctions.h"

void FMemoryFree(void* ptr);

void UEB_BrainFunctions::RestoreFromData(TArray<float>& data, int32 index)
{
    if (data.Num >= saveInnerPropertiesCount + index)
    {
        Mathematics = data.Data[index];
        Navigation = data.Data[index + 1];
        Observation = data.Data[index + 2];
        Communication = data.Data[index + 3];
    }
    // The game takes the array by value and destroys it here.
    if (data.Data)
        FMemoryFree(data.Data);
}
