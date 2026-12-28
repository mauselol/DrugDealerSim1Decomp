// address: 0x1404827c0
// name: ABU_UpgradeLineActor::NextUpgradePrice
// uses: ABU_UpgradeLineActor::GetLevelPrice = 0x140478860
#include "types/ABU_UpgradeLineActor.h"

float ABU_UpgradeLineActor::NextUpgradePrice()
{
    int32 level = CurrentLevel + 1;
    if (CurrentLevel >= MaxLevel)
        level = CurrentLevel;
    return GetLevelPrice(level);
}
