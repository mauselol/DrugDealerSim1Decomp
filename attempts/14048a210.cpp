// address: 0x14048a210
// name: ATS_Manager::RemoveConnection
// attempt: 674 of 699 bytes right, 171 of 172 instructions match
// uses: FMemoryFree = 0x1404ec100
// uses: FMemory_Memcpy = 0x141e3e33e
// uses: TArrayA8ResizeShrink = 0x14048bba0
// uses: Unknown_140489e50 = 0x140489e50
// uses: Unknown_14045a150 = 0x14045a150
#include "types/ATS_Manager.h"
#include "types/FIntSet.h"

struct FElemA8
{
    uint8 Data[0xa8];
};

namespace
{
struct FSetElementId
{
    int32 Index;
    __forceinline FSetElementId() {}
    __forceinline FSetElementId(int32 index) : Index(index) {}
    __forceinline bool IsValidId() const { return Index != -1; }
};

static __forceinline const int32* GetAllocation(const FSetHashBuckets& hash)
{
    uint64 data = (uint64)hash.Secondary;
    return (const int32*)(data | (-(int64)!data & (uint64)&hash.Inline));
}

static __forceinline FSetElementId FindId(const FIntSet& set, int32 key)
{
    if (set.Sparse.Elements.Num - set.Sparse.NumFreeIndices)
    {
        for (FSetElementId id = GetAllocation(set.Hash)[key & ((int64)set.HashSize - 1)];
             id.IsValidId(); id = set.Sparse.Elements.Data[id.Index].NextId)
        {
            if (set.Sparse.Elements.Data[id.Index].Value == key)
                return id;
        }
    }
    return FSetElementId(-1);
}

static __forceinline bool Contains(const FIntSet& set, int32 index)
{
    return FindId(set, index).IsValidId();
}
}

void FMemoryFree(void* ptr);
void FMemory_Memcpy(void* dest, const void* src, uint64 size);
void TArrayA8ResizeShrink(TArray<FElemA8>* arr);
void Unknown_140489e50(FIntSet* set, int32 key);
int32* Unknown_14045a150(FIntSet* set, int32* outId, const int32& value, bool* alreadyInSet);

static inline void RemoveAt(TArray<FTS_ConnectionData>& list, int32 index)
{
    FTS_ConnectionData& item = list.Data[index];
    if (item.UpgradesLog.Data)
        FMemoryFree(item.UpgradesLog.Data);
    if (item.PayLog.Data)
        FMemoryFree(item.PayLog.Data);
    int32 count = list.Num - index - 1;
    if (count)
        FMemory_Memcpy(&list.Data[index], &list.Data[index + 1], (uint64)count * sizeof(FTS_ConnectionData));
    --list.Num;
    TArrayA8ResizeShrink((TArray<FElemA8>*)&list);
}

void ATS_Manager::RemoveConnection(int32 connectionIndex)
{
    if (connectionIndex < EntConnections.Num)
    {
        RemoveAt(EntConnections, connectionIndex);
        int32 numConnections = EntConnections.Num;
        for (int32 i = connectionIndex; i < numConnections; ++i)
        {
            EntConnections.Data[i].OldConnectionIndex = i + 1;
            EntConnections.Data[i].ConnectionIndex = i;
            if (AvailableConnectionUpgrades.Num >= 1)
            {
                int32 newIndex = i;
                for (FTS_ConnectionWorkUpgrade& upgrade : AvailableConnectionUpgrades)
                {
                    if (upgrade.CanUpgradeBeUsedParallel == true)
                    {
                        if (Contains(*(FIntSet*)upgrade.WorkingInConnections_raw, i + 1))
                            Unknown_140489e50((FIntSet*)upgrade.WorkingInConnections_raw, i + 1);
                        if (!Contains(*(FIntSet*)upgrade.WorkingInConnections_raw, i))
                        {
                            int32 id;
                            Unknown_14045a150((FIntSet*)upgrade.WorkingInConnections_raw, &id, newIndex, nullptr);
                        }
                    }
                    else if (upgrade.UsingConnectionIndex == i + 1)
                    {
                        upgrade.UsingConnectionIndex = i;
                    }
                }
            }
        }
    }
}
