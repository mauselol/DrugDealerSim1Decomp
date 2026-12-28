// address: 0x14047db40
// name: ATS_Manager::IsUpgradeAvailableForConn
// uses: DestroySetElements = 0x140465c10
// uses: ATS_Manager::GetUpgradeByIndex = 0x14047ad80
// uses: ATS_Manager::HasUpgradeByIndex = 0x14047b390
// uses: CanUseUpgradeInConnection = 0x14047d4d0
// uses: FMemoryFree = 0x1404ec100
#include "types/ATS_Manager.h"

struct FSetElements
{
    uint8* Data;                                                // 0x0
    int32 Num;                                                  // 0x8
    int32 Max;                                                  // 0xc
    uint8 InlineBits[0x10];                                     // 0x10
    uint32* SecondaryBits;                                      // 0x20
    int32 NumBits;                                              // 0x28
    int32 MaxBits;                                              // 0x2c
    int32 FirstFreeIndex;                                       // 0x30
    int32 NumFreeIndices;                                       // 0x34
};

struct FConnectionIndexSet
{
    FSetElements Elements;
    int32 InlineHash;
    int32* Hash;
    int32 HashSize;
};

void DestroySetElements(FSetElements* elements);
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
    DestroySetElements(&connections.Elements);
    if (upgrade.UpgradeName.Text.Data)
        FMemoryFree(upgrade.UpgradeName.Text.Data);
    return available;
}
