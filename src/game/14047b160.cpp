// address: 0x14047b160
// name: ABU_UpgradeLineActor::HasAllUpgrades
// uses: ABU_UpgradeLineActor::IsAvailable = 0x14047d450
#include "types/ABU_UpgradeLineActor.h"

bool ABU_UpgradeLineActor::HasAllUpgrades()
{
    if (IsAvailable() == true)
        return CurrentLevel == MaxLevel;
    return false;
}
