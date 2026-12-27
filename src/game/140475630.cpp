// address: 0x140475630
// name: AHumanoidActor::GetAddictionDataLevel
// uses: UAddictionComp::GetDataLevel = 0x140477b60
#include "types/AHumanoidActor.h"
#include "types/UAddictionComp.h"

float AHumanoidActor::GetAddictionDataLevel(int32 index, float level)
{
    return AddictionData->GetDataLevel(index, level);
}
