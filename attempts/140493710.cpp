// address: 0x140493710
// name: ABU_ManagerActor::UserSawUpgrades
// attempt: 322 of 1725 bytes right, 235 of 430 instructions match
// uses: StrihashDeprecated = 0x14023a210
// uses: FindFirstSetBit = 0x14023f060
// uses: FCString_Stricmp = 0x1402e0990
// uses: AddStringIndex = 0x14045c190
// uses: DestroyEffectSetElements = 0x140465c80
// uses: sub_140466cc0 = 0x140466cc0
// uses: TArray160ResizeForCopy = 0x14048b1d0
// uses: FMemoryFree = 0x1404ec100
// uses: FNameToString = 0x1405cb260
#include "types/FSetBitIterator.h"
#include "types/ABU_ManagerActor.h"
#include "types/ABU_UpgradeLineActor.h"
#include "types/ABU_UpgradeDetails.h"
#include <intrin.h>

struct FSet;
class AStaticMeshActor;
struct FElem160
{
    uint8 Data[0xa0];
};

uint32 StrihashDeprecated(const wchar_t* text);
void FindFirstSetBit(FSetBitIterator* it);
int32 FCString_Stricmp(const wchar_t* a, const wchar_t* b);
void DestroyEffectSetElements(void* elements);
FSet* sub_140466cc0(FSet* to, const FSet* from);
void TArray160ResizeForCopy(TArray<FElem160>* arr, int32 newMax, int32 prevMax);
void FMemoryFree(void* ptr);
FString* FNameToString(const FName* name, FString* out);

struct UObjectName
{
    uint8 unknown_000[0x18];
    FName Name;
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

void AddStringIndex(void* map, int32* outId, const void* pair, bool* alreadyInSet);

namespace
{
__forceinline const wchar_t* Text(const FString& s)
{
    return s.Text.Num ? s.Text.Data : L"";
}

struct FStringIndexMap
{
    struct FElement
    {
        struct { FString Key; int32 Value; } Pair;
        FSetElementId HashNextId;
        int32 HashIndex;
    };
    TArray<FElement> Elements;
    FAllocationBits AllocationFlags;
    int32 FirstFreeIndex, NumFreeIndices;
    struct
    {
        FSetElementId Inline;
        FSetElementId* Secondary;
        __forceinline FSetElementId* GetAllocation() const
        {
            uint64 a = (uint64)Secondary;
            return (FSetElementId*)(a | (-(int64)!a & (uint64)&Inline));
        }
    } Hash;
    int32 HashSize;

    __forceinline FSetElementId FindId(const FString& key) const
    {
        if (Elements.Num - NumFreeIndices)
        {
            int32 h = StrihashDeprecated(Text(key));
            for (FSetElementId id = Hash.GetAllocation()[h & (HashSize - 1)]; id.IsValidId();
                 id = Elements.Data[id.Index].HashNextId)
            {
                const FString& other = Elements.Data[id.Index].Pair.Key;
                if (FCString_Stricmp(Text(other), Text(key)) == 0)
                    return id;
            }
        }
        return FSetElementId(-1);
    }

    __forceinline int32& operator[](const FString& key)
    {
        FSetElementId id = FindId(key);
        FElement* entry = id.IsValidId() ? Elements.Data + id.Index : nullptr;
        return entry->Pair.Value;
    }

    __forceinline void Add(const FString& key, const int32& value)
    {
        struct { const FString* Key; const int32* Value; } pair = { &key, &value };
        int32 id;
        AddStringIndex(this, &id, &pair, nullptr);
    }
};

struct FActorName : FString
{
    __forceinline FActorName(FName name) { FNameToString(&name, this); }
    __forceinline ~FActorName() { if (Text.Data) FMemoryFree(Text.Data); }
};

template<class Actor>
struct TActorSet
{
    struct FElement
    {
        Actor* Value;
        int32 HashNextId;
        int32 HashIndex;
    };
    TArray<FElement> Elements;
    FAllocationBits AllocationFlags;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    FSetHashBuckets Hash;
    int32 HashSize;

    __forceinline void CopyFrom(const TActorSet& other)
    {
        Elements = {};
        AllocationFlags.SecondaryData = nullptr;
        AllocationFlags.NumBits = AllocationFlags.MaxBits = 0;
        FirstFreeIndex = -1;
        NumFreeIndices = 0;
        Hash.Secondary = nullptr;
        HashSize = 0;
        sub_140466cc0((FSet*)this, (const FSet*)&other);
    }

    __forceinline void Destroy()
    {
        HashSize = 0;
        if (Hash.Secondary)
            FMemoryFree(Hash.Secondary);
        DestroyEffectSetElements(this);
    }
};

using FDetailsSet = TActorSet<ABU_UpgradeDetails>;

struct FBridge
{
    TActorSet<AStaticMeshActor> TargetStaticMeshes;
    FDetailsSet UpgradeDetails;

    __forceinline void CopyFrom(const FBridge& other)
    {
        TargetStaticMeshes.CopyFrom(other.TargetStaticMeshes);
        UpgradeDetails.CopyFrom(other.UpgradeDetails);
    }

    __forceinline void Destroy()
    {
        UpgradeDetails.Destroy();
        TargetStaticMeshes.Destroy();
    }
};

struct FBridgeArray : TArray<FBridge>
{
    __forceinline FBridgeArray(const TArray<FBU_ObjectsToDetailsBridge>& other)
    {
        Data = nullptr;
        const FBridge* source = (const FBridge*)other.Data;
        int32 count = other.Num;
        Num = count;
        if (!count)
            Max = 0;
        else
        {
            TArray160ResizeForCopy((TArray<FElem160>*)this, count, 0);
            FBridge* dest = Data;
            for (; count; --count, ++dest, ++source)
                dest->CopyFrom(*source);
        }
    }

    __forceinline ~FBridgeArray()
    {
        FBridge* item = Data;
        for (int32 count = Num; count; --count, ++item)
            item->Destroy();
        if (Data)
            FMemoryFree(Data);
    }
};

static __forceinline void SeekSetBit(FSetBitIterator& it)
{
    const FAllocationBits& flags = *it.Array;
    uint64 inlineMask = 0ull - (flags.SecondaryData == nullptr);
    const uint32* words = (const uint32*)((uint64)flags.SecondaryData | (inlineMask & (uint64)flags.InlineData));
    int32 num = flags.NumBits;
    int32 lastWord = (num - 1) / 32;
    uint32 remaining = words[it.WordIndex] & it.UnvisitedBitMask;
    while (!remaining)
    {
        ++it.WordIndex;
        it.BaseBitIndex += 32;
        if (it.WordIndex > lastWord)
        {
            it.CurrentBitIndex = num;
            return;
        }
        it.UnvisitedBitMask = ~0u;
        remaining = words[it.WordIndex];
    }
    it.Mask = remaining & (0u - remaining);
    unsigned long bit;
    int32 leading = _BitScanReverse(&bit, it.Mask) ? 31 - bit : 32;
    it.CurrentBitIndex = it.BaseBitIndex + 31 - leading;
    if (it.CurrentBitIndex > num)
        it.CurrentBitIndex = num;
}

static __forceinline FSetBitIterator MakeBitIterator(const FAllocationBits& flags, int32 start)
{
    FSetBitIterator it;
    it.WordIndex = start >> 5;
    it.Mask = 1u << (start & 31);
    it.Array = &flags;
    it.UnvisitedBitMask = ~0u << (start & 31);
    it.CurrentBitIndex = start;
    it.BaseBitIndex = start & ~31;
    if (it.CurrentBitIndex != it.Array->NumBits)
        SeekSetBit(it);
    return it;
}

struct FDetailsIterator
{
    const FDetailsSet* Set;
    FSetBitIterator Bits;

    __forceinline bool operator!=(const FDetailsIterator& other) const
    {
        return Bits.CurrentBitIndex != other.Bits.CurrentBitIndex || Bits.Array != other.Bits.Array || Set != other.Set;
    }
    __forceinline void operator++()
    {
        Bits.UnvisitedBitMask &= ~Bits.Mask;
        FindFirstSetBit(&Bits);
    }
    __forceinline ABU_UpgradeDetails* const& operator*() const { return Set->Elements.Data[Bits.CurrentBitIndex].Value; }
};

__forceinline FDetailsIterator begin(const FDetailsSet& set)
{
    FSetBitIterator bits = MakeBitIterator(set.AllocationFlags, 0);
    FDetailsIterator it = { &set, bits };
    return it;
}

__forceinline FDetailsIterator end(const FDetailsSet& set)
{
    FSetBitIterator bits = MakeBitIterator(set.AllocationFlags, set.AllocationFlags.NumBits);
    FDetailsIterator it = { &set, bits };
    return it;
}

__forceinline int32 MaxUpgradeLevel(const ABU_UpgradeDetails* details)
{
    int32 level = 0;
    if (details->ChangesSet.Num < 1)
        return level;
    for (const FBU_UpgradeDetailsStruct& change : details->ChangesSet)
        level = change.UpgradeLevel > level ? change.UpgradeLevel : level;
    return level;
}
}

void ABU_ManagerActor::UserSawUpgrades()
{
    if (UpgradeLines.Num < 1)
        return;
    for (ABU_UpgradeLineActor* const& line : UpgradeLines)
    {
        FBridgeArray settings(line->UpgradesSettings);
        if (settings.Num >= 1)
        {
            for (const FBridge& bridge : settings)
            {
                FDetailsSet details;
                details.CopyFrom(bridge.UpgradeDetails);
                if (details.Elements.Num - details.NumFreeIndices >= 1)
                {
                    for (ABU_UpgradeDetails* const& detail : details)
                    {
                        FName actorName = ((const UObjectName*)detail)->Name;
                        FActorName name(actorName);
                        int32 level = MaxUpgradeLevel(detail);
                        FStringIndexMap& seen = *(FStringIndexMap*)SeenUpgrades_raw;
                        if (!seen.FindId(name).IsValidId())
                            seen.Add(name, level);
                        else if (seen[name] < level)
                            seen[name] = level;
                    }
                }
                details.Destroy();
            }
        }
    }
}
