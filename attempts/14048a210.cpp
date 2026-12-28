// address: 0x14048a210
// name: ATS_Manager::RemoveConnection
// attempt: 30 of 699 bytes right, 26 of 172 instructions match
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

struct FHashAllocator
{
    int32 Inline;
    int32 unknown_4;
    int32* Secondary;
};

struct FIntSet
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

namespace
{
struct FSetElementId
{
    int32 Index;
    __forceinline FSetElementId() {}
    __forceinline FSetElementId(int32 i) : Index(i) {}
    __forceinline bool IsValidId() const { return Index != -1; }
};
}

void FMemoryFree(void* ptr);
void FMemory_Memmove(void* dest, const void* src, uint64 size);
void TArrayA8ResizeShrink(TArray<FElemA8>* arr);
int32 Unknown_140489e50(FIntSet* set, int32 key);
FSetElementId* Unknown_14045a150(FIntSet* set, FSetElementId* outId, const int32& value, bool* alreadyInSet);

static inline int32* GetData(const FHashAllocator& hash)
{
    return (int32*)((uint64)hash.Secondary | (-static_cast<int64>(!hash.Secondary) & (uint64)&hash.Inline));
}

static __forceinline FSetElementId FindId(const FIntSet& set, int32 key)
{
    if (set.Num - set.NumFreeIndices != 0)
    {
        for (int32 id = GetData(set.Hash)[key & ((int64)set.HashSize - 1)]; id != -1; id = set.Elements[id].NextId)
        {
            if (set.Elements[id].Value == key)
                return FSetElementId(id);
        }
    }
    return FSetElementId(-1);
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
        FMemory_Memmove(list.Data + index, list.Data + index + 1, (uint64)count * sizeof(FTS_ConnectionData));
    --list.Num;
    TArrayA8ResizeShrink((TArray<FElemA8>*)&list);
}

void ATS_Manager::RemoveConnection(int32 connectionIndex)
{
    if (connectionIndex < EntConnections.Num)
    {
        RemoveAt(EntConnections, connectionIndex);
        for (int32 i = connectionIndex; i < EntConnections.Num; ++i)
        {
            EntConnections.Data[i].OldConnectionIndex = i + 1;
            EntConnections.Data[i].ConnectionIndex = i;
            if (AvailableConnectionUpgrades.Num < 1)
                continue;
            for (FTS_ConnectionWorkUpgrade& upgrade : AvailableConnectionUpgrades)
            {
                if (upgrade.CanUpgradeBeUsedParallel == true)
                {
                    FIntSet& set = *(FIntSet*)upgrade.WorkingInConnections_raw;
                    if (FindId(set, i + 1).IsValidId())
                        Unknown_140489e50(&set, i + 1);
                    if (!FindId(set, i).IsValidId())
                    {
                        FSetElementId id;
                        Unknown_14045a150(&set, &id, i, nullptr);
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
