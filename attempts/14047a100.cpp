// address: 0x14047a100
// name: ABU_ManagerActor::GetUnseenData
// attempt: 330 of 3174 bytes right, 229 of 755 instructions match
// uses: StrihashDeprecated = 0x14023a210
// uses: FindFirstSetBit = 0x14023f060
// uses: FStringResize = 0x140246870
// uses: FreeStringIntMap = 0x14029e4d0
// uses: FCString_Stricmp = 0x1402e0990
// uses: Unknown_14045dca0 = 0x14045dca0
// uses: Unknown_1404635b0_Type::Unknown_1404635b0 = 0x1404635b0
// uses: DestroyEffectSetElements = 0x140465c80
// uses: Unknown_1404665c0 = 0x1404665c0
// uses: sub_140466cc0 = 0x140466cc0
// uses: TArray160ResizeForCopy = 0x14048b1d0
// uses: TArray24ResizeGrow = 0x14048b7c0
// uses: TArray32ResizeGrow = 0x14048b850
// uses: FMemoryFree = 0x1404ec100
// uses: FNameToString = 0x1405cb260
// uses: FMemoryMove = 0x141e3e34a
#include "types/FSetBitIterator.h"
#include "types/ABU_ManagerActor.h"
#include "types/ABU_UpgradeLineActor.h"
#include "types/ABU_UpgradeDetails.h"
#include <intrin.h>

struct FSet;
struct FElem24
{
    uint8 Data[0x18];
};
struct FElem32
{
    uint8 Data[0x20];
};
struct FElem160
{
    uint8 Data[0xa0];
};

struct FEntry
{
    FString Text;
    int32 A;
    int32 B;
};

struct Unknown_1404635b0_Type
{
    int64 Id;
    TArray<FEntry> Items;
    int32 Value;

    Unknown_1404635b0_Type* Unknown_1404635b0(const Unknown_1404635b0_Type& other);
};

uint32 StrihashDeprecated(const wchar_t* text);
void FindFirstSetBit(FSetBitIterator* it);
void FStringResize(TArray<wchar_t>* arr, int32 newNum, int32 oldMax);
void FreeStringIntMap(void* map, int32 slack);
int32 FCString_Stricmp(const wchar_t* a, const wchar_t* b);
void Unknown_14045dca0(FAllocationBits* bits, bool value, int32 numBits);
void DestroyEffectSetElements(void* elements);
TArray<Unknown_1404635b0_Type>* Unknown_1404665c0(TArray<Unknown_1404635b0_Type>* outData, const TArray<Unknown_1404635b0_Type>* src);
FSet* sub_140466cc0(FSet* to, const FSet* from);
void TArray160ResizeForCopy(TArray<FElem160>* arr, int32 newMax, int32 prevMax);
void TArray24ResizeGrow(TArray<FElem24>* arr);
void TArray32ResizeGrow(TArray<FElem32>* arr);
void FMemoryFree(void* ptr);
FString* FNameToString(const FName* name, FString* out);
void* FMemoryMove(void* dst, const void* src, uint64 size);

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
    __forceinline FSetElementId() = default;
    __forceinline FSetElementId(int32 i) : Index(i) {}
    __forceinline bool IsValidId() const { return Index != -1; }
};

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
        FSetElementId Inline[2];
        FSetElementId* Secondary;
        __forceinline FSetElementId* GetAllocation()
        {
            uint64 a = (uint64)Secondary;
            return (FSetElementId*)(a | (-(int64)!a & (uint64)Inline));
        }
    } Hash;
    int32 HashSize;

    __forceinline FSetElementId FindId(const FString& key)
    {
        if (Elements.Num - NumFreeIndices)
        {
            int32 h = StrihashDeprecated(Text(key));
            for (FSetElementId id = Hash.GetAllocation()[h & ((int64)HashSize - 1)]; id.IsValidId();
                 id = Elements.Data[id.Index].HashNextId)
                if (FCString_Stricmp(Text(Elements.Data[id.Index].Pair.Key), Text(key)) == 0)
                    return id;
        }
        return FSetElementId(-1);
    }

    __forceinline int32& operator[](const FString& key)
    {
        FSetElementId id = FindId(key);
        FElement* entry = id.IsValidId() ? Elements.Data + id.Index : nullptr;
        return entry->Pair.Value;
    }
};

struct FActorName : FString
{
    __forceinline FActorName(FName name) { FNameToString(&name, this); }
    __forceinline ~FActorName() { if (Text.Data) FMemoryFree(Text.Data); }
};

struct FDetailsSet
{
    struct FElement
    {
        ABU_UpgradeDetails* Value;
        int32 HashNextId;
        int32 HashIndex;
    };
    TArray<FElement> Elements;
    FAllocationBits AllocationFlags;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    int32 InlineHash;
    int32* SecondaryHash;
    int32 HashSize;

    __forceinline FDetailsSet(const FDetailsSet& other) { Copy(other); }

    __forceinline void Copy(const FDetailsSet& other)
    {
        Elements.Data = nullptr;
        Elements.Num = 0;
        Elements.Max = 0;
        AllocationFlags.SecondaryData = nullptr;
        AllocationFlags.NumBits = 0;
        AllocationFlags.MaxBits = 0;
        FirstFreeIndex = -1;
        NumFreeIndices = 0;
        SecondaryHash = nullptr;
        HashSize = 0;
        sub_140466cc0((FSet*)this, (const FSet*)&other);
    }

    __forceinline ~FDetailsSet()
    {
        HashSize = 0;
        if (SecondaryHash)
            FMemoryFree(SecondaryHash);
        DestroyEffectSetElements(this);
    }
};

struct FBridge
{
    FDetailsSet TargetStaticMeshes;
    FDetailsSet UpgradeDetails;
};

struct FBridgeArray
{
    FBridge* Data;
    int32 Num;
    int32 Max;

    __forceinline FBridgeArray(const TArray<FBU_ObjectsToDetailsBridge>& other)
    {
        const FBridge* source = (const FBridge*)other.Data;
        int32 count = other.Num;
        Data = nullptr;
        Num = count;
        if (!count)
            Max = 0;
        else
        {
            TArray160ResizeForCopy((TArray<FElem160>*)this, count, 0);
            FBridge* dest = Data;
            for (; count; --count, ++dest, ++source)
            {
                dest->TargetStaticMeshes.Copy(source->TargetStaticMeshes);
                dest->UpgradeDetails.Copy(source->UpgradeDetails);
            }
        }
    }

    __forceinline ~FBridgeArray()
    {
        FBridge* item = Data;
        for (int32 count = Num; count; --count, ++item)
            item->~FBridge();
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
    FDetailsIterator it = { &set, MakeBitIterator(set.AllocationFlags, 0) };
    return it;
}

__forceinline FDetailsIterator end(const FDetailsSet& set)
{
    FDetailsIterator it = { &set, MakeBitIterator(set.AllocationFlags, set.AllocationFlags.NumBits) };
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

__forceinline void CopyString(FString* dest, const FString& source)
{
    dest->Text.Data = nullptr;
    int32 length = source.Text.Num;
    const wchar_t* chars = source.Text.Data;
    dest->Text.Num = length;
    if (length == 0)
    {
        dest->Text.Max = 0;
    }
    else
    {
        FStringResize(&dest->Text, length, 0);
        FMemoryMove(dest->Text.Data, chars, (uint64)length * 2);
    }
}
}

bool ABU_ManagerActor::GetUnseenData(TArray<Unknown_1404635b0_Type>* outData)
{
    TArray<Unknown_1404635b0_Type> result;
    result.Data = nullptr;
    result.Num = 0;
    result.Max = 0;

    FStringIndexMap seenMap;
    seenMap.Elements.Data = nullptr;
    seenMap.Elements.Num = 0;
    seenMap.Elements.Max = 0;
    seenMap.AllocationFlags.InlineData[0] = 0;
    seenMap.AllocationFlags.InlineData[1] = 0;
    seenMap.AllocationFlags.InlineData[2] = 0;
    seenMap.AllocationFlags.InlineData[3] = 0;
    seenMap.AllocationFlags.SecondaryData = nullptr;
    seenMap.AllocationFlags.NumBits = 0;
    seenMap.AllocationFlags.MaxBits = 0;
    seenMap.FirstFreeIndex = 0;
    seenMap.NumFreeIndices = 0;
    seenMap.Hash.Inline[0] = 0;
    seenMap.Hash.Inline[1] = 0;
    seenMap.Hash.Secondary = nullptr;
    seenMap.HashSize = 0;
    Unknown_14045dca0(&seenMap.AllocationFlags, false, 0);
    seenMap.FirstFreeIndex = -1;
    seenMap.NumFreeIndices = 0;
    seenMap.Hash.Secondary = nullptr;
    seenMap.HashSize = 0;

    if (UpgradeLines.Num >= 1)
    {
        for (ABU_UpgradeLineActor* line : UpgradeLines)
        {
            FActorName lineName(((UObjectName*)line)->Name);
            FBridgeArray settings(line->UpgradesSettings);
            if (settings.Num >= 1)
            {
                const FBridge* last = settings.Data + settings.Num;
                for (const FBridge* bridge = settings.Data; bridge != last; ++bridge)
                {
                    FDetailsSet details(bridge->UpgradeDetails);
                    if (details.Elements.Num - details.NumFreeIndices >= 1)
                    {
                        for (ABU_UpgradeDetails* const& detail : details)
                        {
                            FActorName name(((UObjectName*)detail)->Name);
                            int32 level = MaxUpgradeLevel(detail);
                            FStringIndexMap& seen = *(FStringIndexMap*)SeenUpgrades_raw;
                            if (!seen.FindId(name).IsValidId() || seen[name] < level)
                            {
                                FEntry entry;
                                CopyString(&entry.Text, name);
                                entry.A = -1;
                                entry.B = 0;
                                if (seen.FindId(name).IsValidId())
                                {
                                    int32 oldLevel = seen[name];
                                    entry.A = oldLevel;
                                    entry.B = level - oldLevel + 1;
                                }

                                int32 groupIdx;
                                if (seenMap.FindId(lineName).IsValidId())
                                {
                                    groupIdx = seenMap[lineName];
                                }
                                else
                                {
                                    Unknown_1404635b0_Type group;
                                    group.Id = (int64)line;
                                    group.Items.Data = nullptr;
                                    group.Items.Num = 0;
                                    group.Items.Max = 0;
                                    group.Value = 0;

                                    int32 prevNum = result.Num;
                                    int32 newNum = prevNum + 1;
                                    result.Num = newNum;
                                    if (newNum > result.Max)
                                        TArray32ResizeGrow(reinterpret_cast<TArray<FElem32>*>(&result));
                                    result.Data[prevNum].Unknown_1404635b0(group);

                                    FEntry* items = group.Items.Data;
                                    for (int32 i = group.Items.Num; i; --i, ++items)
                                    {
                                        if (items->Text.Text.Data)
                                            FMemoryFree(items->Text.Text.Data);
                                    }
                                    if (group.Items.Data)
                                        FMemoryFree(group.Items.Data);
                                    groupIdx = prevNum;
                                }

                                if (groupIdx >= 0)
                                {
                                    Unknown_1404635b0_Type& target = result.Data[groupIdx];
                                    int32 prevItems = target.Items.Num;
                                    int32 newItems = prevItems + 1;
                                    target.Items.Num = newItems;
                                    if (newItems > target.Items.Max)
                                        TArray24ResizeGrow(reinterpret_cast<TArray<FElem24>*>(&target.Items));
                                    FEntry& dstEntry = target.Items.Data[prevItems];
                                    CopyString(&dstEntry.Text, entry.Text);
                                    dstEntry.A = entry.A;
                                    dstEntry.B = entry.B;
                                }

                                if (entry.Text.Text.Data)
                                    FMemoryFree(entry.Text.Text.Data);
                            }
                        }
                    }
                }
            }
        }
    }

    Unknown_1404665c0(outData, &result);

    seenMap.HashSize = 0;
    if (seenMap.Hash.Secondary)
        FMemoryFree(seenMap.Hash.Secondary);
    FreeStringIntMap(&seenMap, 0);
    if (seenMap.AllocationFlags.SecondaryData)
        FMemoryFree(seenMap.AllocationFlags.SecondaryData);
    if (seenMap.Elements.Data)
        FMemoryFree(seenMap.Elements.Data);

    Unknown_1404635b0_Type* groups = result.Data;
    for (int32 g = result.Num; g; --g, ++groups)
    {
        FEntry* items = groups->Items.Data;
        for (int32 i = groups->Items.Num; i; --i, ++items)
        {
            if (items->Text.Text.Data)
                FMemoryFree(items->Text.Text.Data);
        }
        if (groups->Items.Data)
            FMemoryFree(groups->Items.Data);
    }
    if (result.Data)
        FMemoryFree(result.Data);

    return false;
}
