// address: 0x14047db40
// name: ATS_Manager::IsUpgradeAvailableForConn
// uses: DestroySetElements = 0x140465c10
// uses: ATS_Manager::GetUpgradeByIndex = 0x14047ad80
// uses: ATS_Manager::HasUpgradeByIndex = 0x14047b390
// uses: CanUseUpgradeInConnection = 0x14047d4d0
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
bool CanUseUpgradeInConnection(const FTS_ConnectionWorkUpgrade& upgrade, int32 connectionIndex);

bool ATS_Manager::IsUpgradeAvailableForConn(int32 connectionIndex, int32 upgradeIndex)
{
    if (HasUpgradeByIndex(upgradeIndex) != true || connectionIndex >= EntConnections.Num)
        return false;

    FTS_ConnectionWorkUpgrade upgrade = GetUpgradeByIndex(upgradeIndex);
    bool available;
    if (EntConnections.Data[connectionIndex].BeeingRaided || EntConnections.Data[connectionIndex].RaidedEntranceA || EntConnections.Data[connectionIndex].RaidedEntranceB ||
        upgrade.UnlockProgress > EntConnections.Data[connectionIndex].DugDistance / EntConnections.Data[connectionIndex].TotalDistance ||
        (upgrade.CheckForDistance && EntConnections.Data[connectionIndex].DugDistance < upgrade.MinUnlockDistance))
        available = false;
    else
        available = CanUseUpgradeInConnection(upgrade, connectionIndex);

    // The shared upgrade layout stores its TSet<int32> as raw storage.
    auto& connections = *reinterpret_cast<FConnectionIndexSet*>(upgrade.WorkingInConnections_raw);
    connections.HashSize = 0;
    if (connections.Hash)
        FMemoryFree(connections.Hash);
    DestroySetElements(connections.Elements);
    if (upgrade.UpgradeName.Text.Data)
        FMemoryFree(upgrade.UpgradeName.Text.Data);
    return available;
}
