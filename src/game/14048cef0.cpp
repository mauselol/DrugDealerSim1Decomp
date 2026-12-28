// address: 0x14048cef0
// name: UEB_BodyHealth::RestoreFromData
// uses: FMemoryFree = 0x1404ec100
#include "types/UEB_BodyHealth.h"

void FMemoryFree(void* ptr);

void UEB_BodyHealth::RestoreFromData(TArray<float>& data, int32 index)
{
    if (data.Num >= saveInnerPropertiesCount + index)
    {
        nervousSystem = data.Data[index];
        digestiveSystem = data.Data[index + 1];
        urinaryTract = data.Data[index + 2];
        liver = data.Data[index + 3];
        kidneys = data.Data[index + 4];
        circulatory = data.Data[index + 5];
        respiratory = data.Data[index + 6];
        heart = data.Data[index + 7];
    }
    // The game takes the array by value and destroys it here.
    if (data.Data)
        FMemoryFree(data.Data);
}
