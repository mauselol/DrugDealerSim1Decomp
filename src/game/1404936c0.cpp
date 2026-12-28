// address: 0x1404936c0
// name: ABU_UpgradeLineActor::UpgradeToLevel
// uses: ABU_UpgradeLineActor::IsAvailable = 0x14047d450
#include "types/ABU_UpgradeLineActor.h"

bool ABU_UpgradeLineActor::UpgradeToLevel(int32 level)
{
    if (IsAvailable() == true)
    {
        if (CurrentLevel < MaxLevel)
        {
            CurrentLevel = level;
            return true;
        }
        else
            return false;
    }
    else
        return false;
}
