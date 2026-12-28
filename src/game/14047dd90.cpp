// address: 0x14047dd90
// name: ATS_Manager::IsUpgradeVisibleInConn
// uses: DestroySetElements = 0x140465c10
// uses: ATS_Manager::GetUpgradeByIndex = 0x14047ad80
// uses: ATS_Manager::HasUpgradeByIndex = 0x14047b390
// uses: FMemoryFree = 0x1404ec100
#include "types/ATS_Manager.h"

struct FConnectionIndexSet
{
    uint8 Elements[0x38];
    int32 InlineHash;
    int32* Hash;
    int32 HashSize;
};

void DestroySetElements(void* elements);
void FMemoryFree(void* ptr);

bool ATS_Manager::IsUpgradeVisibleInConn(int32 connectionIndex, int32 upgradeIndex)
{
    if (HasUpgradeByIndex(upgradeIndex) != true || connectionIndex >= EntConnections.Num)
        return false;

    FTS_ConnectionWorkUpgrade upgrade = GetUpgradeByIndex(upgradeIndex);
    bool visible;
    if (!upgrade.Enabled)
        visible = false;
    else if (upgrade.CanUpgradeBeUsedParallel != true && upgrade.UsingConnectionIndex != -1 &&
             upgrade.UsingConnectionIndex != connectionIndex)
        visible = false;
    else
        visible = true;

    // The shared upgrade layout stores its TSet<int32> as raw storage.
    auto& connections = *reinterpret_cast<FConnectionIndexSet*>(upgrade.WorkingInConnections_raw);
    connections.HashSize = 0;
    if (connections.Hash)
        FMemoryFree(connections.Hash);
    DestroySetElements(connections.Elements);
    if (upgrade.UpgradeName.Text.Data)
        FMemoryFree(upgrade.UpgradeName.Text.Data);
    return visible;
}
