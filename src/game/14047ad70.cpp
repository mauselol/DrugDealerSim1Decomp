// address: 0x14047ad70
// name: ABU_UpgradeLineActor::GetUpgradeCost
// uses: ABU_UpgradeLineActor::GetLevelPrice = 0x140478860
#include "types/ABU_UpgradeLineActor.h"

float ABU_UpgradeLineActor::GetUpgradeCost(int32 level)
{
    return GetLevelPrice(level);
}
