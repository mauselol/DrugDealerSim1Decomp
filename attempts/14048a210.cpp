// address: 0x14048a210
// name: ATS_Manager::RemoveConnection
// attempt: 61 of 699 bytes right, 40 of 172 instructions match
// uses: FMemoryFree = 0x1404ec100
// uses: FMemory_Memmove = 0x141e3e33e
// uses: TArrayA8ResizeShrink = 0x14048bba0
// uses: Unknown_140489e50 = 0x140489e50
// uses: Unknown_14045a150 = 0x14045a150
#include "types/ATS_Manager.h"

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
    __forceinline FSetElementId(int32 i) : Index(i) {}
    __forceinline bool IsValidId() const { return Index != -1; }
};

struct FHashAllocator
{
    int32 Inline[2];
    int32* Secondary;
    __forceinline int32* GetAllocation() const
    {
        uint64 a = (uint64)Secondary;
        return (int32*)(a | (-(int64)!a & (uint64)Inline));
    }
};

struct FIntSetView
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
}

void FMemoryFree(void* ptr);
void FMemory_Memmove(void* dest, const void* src, uint64 size);
void TArrayA8ResizeShrink(TArray<FElemA8>* arr);
int32 Unknown_140489e50(void* set, int32 key);
int32* Unknown_14045a150(void* set, int32* outId, const int32& value, bool* alreadyInSet);

static __forceinline FSetElementId FindId(const FIntSetView& set, int32 key)
{
    if (set.Num - set.NumFreeIndices != 0)
    {
        for (FSetElementId id = set.Hash.GetAllocation()[key & ((int64)set.HashSize - 1)]; id.IsValidId(); id = set.Elements[id.Index].NextId)
        {
            if (set.Elements[id.Index].Value == key)
                return id;
        }
    }
    return FSetElementId(-1);
}

static __forceinline FSetElementId AddToSet(FIntSetView& set, int32 value)
{
    FSetElementId id;
    Unknown_14045a150(&set, &id.Index, value, nullptr);
    return id;
}

static inline void RemoveAt(TArray<FTS_ConnectionData>& list, int32 index)
{
    FTS_ConnectionData& item = list.Data[index];
    if (item.UpgradesLog.Data)
        FMemoryFree(item.UpgradesLog.Data);
    if (item.PayLog.Data)
        FMemoryFree(item.PayLog.Data);
    int32 count = list.Num - index - 1;
    if (count)
        FMemory_Memmove(&list.Data[index], &list.Data[index + 1], (uint64)count * sizeof(FTS_ConnectionData));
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
                        FIntSetView& set = *(FIntSetView*)upgrade.WorkingInConnections_raw;
                        if (FindId(set, i + 1).IsValidId())
                            Unknown_140489e50(&set, i + 1);
                        if (!FindId(set, i).IsValidId())
                        {
                            FSetElementId id;
                            Unknown_14045a150(&set, &id.Index, newIndex, nullptr);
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
