// address: 0x140478b80
// name: ABU_UpgradeDetails::GetMaxUpgradeLevel
#include "types/ABU_UpgradeDetails.h"

int32 ABU_UpgradeDetails::GetMaxUpgradeLevel()
{
    int32 maxLevel = 0;
    if (ChangesSet.Num < 1)
        return 0;
    for (const FBU_UpgradeDetailsStruct& change : ChangesSet)
    {
        if (change.UpgradeLevel > maxLevel)
            maxLevel = change.UpgradeLevel;
    }
    return maxLevel;
}
