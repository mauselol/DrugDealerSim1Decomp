// address: 0x14047d560
// name: ABU_UpgradeLineActor::IsAvailableForUpgrade
// uses: ABU_UpgradeLineActor::IsAvailable = 0x14047d450
#include "types/ABU_UpgradeLineActor.h"

bool ABU_UpgradeLineActor::IsAvailableForUpgrade()
{
    if (IsAvailable() == true)
    {
        if (CurrentLevel < MaxLevel)
            return true;
        else
            return false;
    }
    else
        return false;
}
