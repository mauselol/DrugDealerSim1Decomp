// address: 0x140487d50
// name: ATS_Manager::RecalcTunnelsRates
// attempt: 314 of 727 bytes right, 114 of 155 instructions match
// uses: ATS_Manager::RecalcProgressReports = 0x140487a60
#include "types/ATS_Manager.h"

namespace
{
struct FSetElementId
{
    int32 Index;
    __forceinline FSetElementId() : Index(-1) {}
    __forceinline FSetElementId(int32 i) : Index(i) {}
    __forceinline bool IsValidId() const { return Index != -1; }
    __forceinline operator int32() const { return Index; }
};
struct IntSetElement
{
    int32 Value;
    FSetElementId HashNextId;
    int32 HashIndex;
};
template <class T> __forceinline T* IfAThenAElseB(T* A, T* B)
{
    return reinterpret_cast<T*>(reinterpret_cast<int64>(A) | (-(int64)!A & reinterpret_cast<int64>(B)));
}
struct FHashAllocator
{
    int32 InlineData[2];
    FSetElementId* SecondaryData;
    __forceinline FSetElementId* GetAllocation() const
    {
        return IfAThenAElseB<FSetElementId>(SecondaryData, (FSetElementId*)InlineData);
    }
};
struct IntSet
{
    TArray<IntSetElement> Elements;
    uint8 AllocationFlags[0x20];
    int32 FirstFreeIndex, NumFreeIndices;
    FHashAllocator Hash;
    int32 HashSize;

    __forceinline int32 Num() const { return Elements.Num - NumFreeIndices; }
    __forceinline FSetElementId GetTypedHash(int32 HashIndex) const
    {
        return Hash.GetAllocation()[HashIndex & (HashSize - 1)];
    }
    __forceinline FSetElementId FindId(int32 Key) const
    {
        if (Num())
        {
            for (FSetElementId ElementId = GetTypedHash(Key); ElementId.IsValidId(); ElementId = Elements.Data[ElementId].HashNextId)
            {
                if (Elements.Data[ElementId].Value == Key) return ElementId;
            }
        }
        return FSetElementId();
    }
    __forceinline bool Contains(int32 Key) const { FSetElementId Id = FindId(Key); return Id.IsValidId(); }
};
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
                        if (!reinterpret_cast<const IntSet*>(upgrade.WorkingInConnections_raw)->Contains(conn.ConnectionIndex))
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
