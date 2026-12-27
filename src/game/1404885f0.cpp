// address: 0x1404885f0
// name: ABU_UpgradeLineActor::RefreshDetails
// uses: ABU_UpgradeLineActor::ProcessForLevel = 0x1404848c0
#include "types/ABU_UpgradeLineActor.h"

void ABU_UpgradeLineActor::RefreshDetails()
{
    ProcessForLevel(CurrentLevel);
}
