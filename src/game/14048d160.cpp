// address: 0x14048d160
// name: UEB_Physical::RestoreFromData
// uses: FMemoryFree = 0x1404ec100
#include "types/UEB_Physical.h"

void FMemoryFree(void* ptr);

void UEB_Physical::RestoreFromData(TArray<float>& data, int32 index)
{
    if (data.Num >= saveInnerPropertiesCount + index)
    {
        MovementSpeed = data.Data[index];
        staminaMultiplier = data.Data[index + 1];
        MovementCoordination = data.Data[index + 2];
        IrisDisfunction = data.Data[index + 3];
        Seizures = data.Data[index + 4];
    }
    // The game takes the array by value and frees it here.
    if (data.Data) FMemoryFree(data.Data);
}
