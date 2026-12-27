// address: 0x140488600
// name: ABU_UpgradeLineActor::RefreshDetailsAfterLoad
// uses: ABU_UpgradeLineActor::AdaptMaxLevel = 0x1404686e0
// uses: ABU_UpgradeLineActor::ProcessForLevel = 0x1404848c0
#include "types/ABU_UpgradeLineActor.h"

void ABU_UpgradeLineActor::RefreshDetailsAfterLoad()
{
    if (MaxLevelAutoAdaptAfterLoad)
        AdaptMaxLevel();

    if (CurrentLevel >= 0)
    {
        for (int32 level = 0; level <= CurrentLevel; ++level)
            ProcessForLevel(level);
    }
}
