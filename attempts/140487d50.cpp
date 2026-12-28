// address: 0x140487d50
// name: ATS_Manager::RecalcTunnelsRates
// attempt: 313 of 727 bytes right, 111 of 155 instructions match
// uses: ATS_Manager::RecalcProgressReports = 0x140487a60
#include "types/ATS_Manager.h"

struct FHashAllocator
{
    int32 Inline;
    int32 unknown_4;
    int32* Secondary;
};

static inline int32* GetData(const FHashAllocator& hash)
{
    return (int32*)((uint64)hash.Secondary | (-(int64)!hash.Secondary & (uint64)&hash.Inline));
}

// The shared upgrade layout stores its TSet<int32> as raw storage.
struct FConnectionSet
{
    struct FElement { int32 Value; int32 NextId; int32 HashIndex; } * Elements;
    int32 Num;
    int32 Max;
    uint8 AllocationFlags[0x20];
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    FHashAllocator Hash;
    int32 HashSize;
};

static __forceinline int32 FindId(const FConnectionSet& set, int32 key)
{
    if (set.Num - set.NumFreeIndices != 0)
    {
        int64 bucket = (int64)(set.HashSize - 1) & key;
        int32 id = GetData(set.Hash)[bucket];
        while (id != -1)
        {
            if (set.Elements[id].Value == key)
                return id;
            id = set.Elements[id].NextId;
        }
    }
    return -1;
}

static inline bool Contains(const FConnectionSet& set, int32 key)
{
    return FindId(set, key) != -1;
}

void ATS_Manager::RecalcTunnelsRates()
{
    if (EntConnections.Num >= 1)
    {
        int32 upgradeCount = AvailableConnectionUpgrades.Num;
        for (FTS_ConnectionData& conn : EntConnections)
        {
            float digSpeed = MeterDigSpeedPerWorkerPerGameHour * BaseStartWorkers * BaseWorkersEffieciency;
            float hourCost = PricePerHour * BaseStartWorkers;
            float meterCost = MeterDigBasePrice;
            float walkFactor = 0.0f;
            float prolongFactor = 0.0f;
            float seekFactor = 0.0f;
            float walkSpeed = WorkersWalkBaseSpeedMetersPerGameHour;
            float digTime = DigTimeHours;
            if (conn.UpgradesLog.Num >= 1)
            for (const FTS_UpgradeBuyData& bought : conn.UpgradesLog)
            {
                if (bought.UpgradeIndex < upgradeCount)
                {
                    const FTS_ConnectionWorkUpgrade& upgrade = AvailableConnectionUpgrades.Data[bought.UpgradeIndex];
                    if (!upgrade.Enabled)
                        continue;
                    if (upgrade.CanUpgradeBeUsedParallel == true)
                    {
                        if (!Contains(*reinterpret_cast<const FConnectionSet*>(upgrade.WorkingInConnections_raw), conn.ConnectionIndex))
                            continue;
                    }
                    else if (upgrade.UsingConnectionIndex != conn.ConnectionIndex)
                        continue;

                    float addedCost = 0.0f;
                    if (upgrade.AdditionalWorkersCount > 0)
                    {
                        float workers = (float)upgrade.AdditionalWorkersCount;
                        digSpeed += workers * MeterDigSpeedPerWorkerPerGameHour * upgrade.AdditionalWorkersEfficiency;
                        addedCost = workers * PricePerHour;
                    }
                    hourCost += addedCost + upgrade.AdditionalCostPerHour;
                    meterCost += upgrade.AdditionalCostPerMeter;
                    walkFactor += upgrade.WorkersWalkSpeedFactor;
                    prolongFactor += upgrade.WorkProlongFactor;
                    seekFactor += upgrade.DEARaidSeekSpeedFactor;
                }
            }
            conn.CurrentDigSpeedPerHour = digSpeed;
            conn.CurrentHourCost = hourCost;
            conn.CurrentMeterCost = meterCost;
            conn.CurrentWorkersWalkSpeed = (walkFactor + 1.0f) * walkSpeed;
            if (!(conn.CurrentWorkersWalkSpeed > MinWorkersWalkSpeedAbsClamp))
                conn.CurrentWorkersWalkSpeed = MinWorkersWalkSpeedAbsClamp;
            conn.CurrentWorkDigTime = (prolongFactor + 1.0f) * digTime;
            if (!(conn.CurrentWorkDigTime > MinDigTimeHoursAbsClamp))
                conn.CurrentWorkDigTime = MinDigTimeHoursAbsClamp;
            conn.CurrentDEASeekSpeedFactor = seekFactor;
            if (!(conn.CurrentDEASeekSpeedFactor > MinDEASeekSpeedAbsClamp))
                conn.CurrentDEASeekSpeedFactor = MinDEASeekSpeedAbsClamp;
        }
    }
    RecalcProgressReports();
}
