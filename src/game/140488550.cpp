// address: 0x140488550
// name: ABU_ManagerActor::RefreshBuildingObjects
// uses: ABU_UpgradeLineActor::AdaptMaxLevel = 0x1404686e0
// uses: ABU_UpgradeLineActor::ProcessForLevel = 0x1404848c0
#include "types/ABU_ManagerActor.h"
#include "types/ABU_UpgradeLineActor.h"

void ABU_ManagerActor::RefreshBuildingObjects()
{
    if (UpgradeLines.Num < 1)
        return;

    for (ABU_UpgradeLineActor* line : UpgradeLines)
    {
        if (line->MaxLevelAutoAdaptAfterLoad)
        {
            line->AdaptMaxLevel();
        }
        if (line->CurrentLevel >= 0)
        {
            for (int32 level = 0; level <= line->CurrentLevel; level++)
            {
                line->ProcessForLevel(level);
            }
        }
    }
}
