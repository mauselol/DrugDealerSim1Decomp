// address: 0x1404827c0
// name: ABU_UpgradeLineActor::NextUpgradePrice
// uses: ABU_UpgradeLineActor::GetLevelPrice = 0x140478860
#include "types/ABU_UpgradeLineActor.h"

float ABU_UpgradeLineActor::NextUpgradePrice()
{
    int32 level = CurrentLevel;
    int32 next = level + 1;
    return GetLevelPrice(level < MaxLevel ? next : level);
}
