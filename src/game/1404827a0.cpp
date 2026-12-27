// address: 0x1404827a0
// name: ABU_UpgradeLineActor::NextUpgradeLevel
#include "types/ABU_UpgradeLineActor.h"

int32 ABU_UpgradeLineActor::NextUpgradeLevel()
{
    return CurrentLevel < MaxLevel ? CurrentLevel + 1 : CurrentLevel;
}
