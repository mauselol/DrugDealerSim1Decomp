// address: 0x140479f30
// name: AHumanoidActor::GetToleranceDataLevel
// uses: UAddictionComp::GetDataLevel = 0x140477b60
#include "types/AHumanoidActor.h"
#include "types/UAddictionComp.h"

float AHumanoidActor::GetToleranceDataLevel(int32 index, float level)
{
    return ToleranceData->GetDataLevel(index, level);
}
