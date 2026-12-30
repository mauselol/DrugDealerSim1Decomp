// address: 0x14046d150
// name: ATS_Manager::CalcNextIndexBasedOnIndex
// uses: FindFirstSetBit = 0x14023f060
// uses: FStringResize = 0x140246870
// uses: Unknown_14045bbe0 = 0x14045bbe0
// uses: FreeIntStringMap = 0x140474730
// uses: FMemoryMove = 0x141e3e34a
#include "types/ATS_Manager.h"
#include "types/FSetBitIterator.h"
#include <intrin.h>

namespace {
struct FSetElementId
{
    int32 Index;
    __forceinline FSetElementId() {}
    __forceinline FSetElementId(int32 index) : Index(index) {}
    __forceinline bool IsValidId() const { return Index != -1; }
};

// Unreal's IfAThenAElseB: the secondary allocation if there is one, else the inline bucket.
struct FHashAllocator
{
    FSetElementId Inline;
    FSetElementId* Secondary;
    __forceinline FSetElementId* GetAllocation() const
    {
        const uint64 secondary = (uint64)Secondary;
        const uint64 inlineMask = -(int64)(!secondary);
        return (FSetElementId*)(secondary | (inlineMask & (uint64)&Inline));
    }
};

// A TMap with the lookups that this function needs.
template <class K, class V>
struct TMapView
{
    struct FElement
    {
        struct
        {
            K Key;
            V Value;
        } Pair;
        FSetElementId HashNextId;
        int32 HashIndex;
    };

    TArray<FElement> Elements;
    FAllocationBits Flags;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    FHashAllocator Hash;
    int32 HashSize;

    __forceinline int32 Num() const { return Elements.Num - NumFreeIndices; }
    __forceinline FSetElementId& GetTypedHash(int32 hashIndex) const
    {
        return Hash.GetAllocation()[hashIndex & (HashSize - 1)];
    }
    // For integer keys, which are their own hash.
    __forceinline FSetElementId FindId(K key) const
    {
        if (Num())
        {
            for (FSetElementId id = GetTypedHash(key); id.IsValidId(); id = Elements.Data[id.Index].HashNextId)
            {
                if (Elements.Data[id.Index].Pair.Key == key)
                    return id;
            }
        }
        return FSetElementId(-1);
    }
    __forceinline bool Contains(K key) const { return FindId(key).IsValidId(); }
    __forceinline FElement* Find(K key) const
    {
        FSetElementId id = FindId(key);
        return id.IsValidId() ? &Elements.Data[id.Index] : nullptr;
    }
    __forceinline V& FindChecked(K key) const { return Find(key)->Pair.Value; }
};

typedef TMapView<FString, int32> FIndexMap;
typedef TMapView<int32, FString> FNameMap;

// The key and value that are about to be added.
struct FNamePair
{
    const int32* Key;
    const FString* Value;
};

struct FIndexIterator
{
    const FIndexMap* Map;
    FSetBitIterator Bits;
};
}

void FindFirstSetBit(FSetBitIterator* it);
void FreeIntStringMap(void* map, int32 value);
void FStringResize(TArray<wchar_t>* arr, int32 newNum, int32 oldMax);
void* FMemoryMove(void* dst, const void* src, uint64 size);
void Unknown_14045bbe0(void* map, int32* outId, const FNamePair* pair, bool* alreadyInSet);

static inline void Advance(FSetBitIterator& it)
{
    it.UnvisitedBitMask &= ~it.Mask;
    FindFirstSetBit(&it);
}

static inline const uint32* BitWords(const FAllocationBits& flags)
{
    uint64 inlineMask = 0ull - (flags.SecondaryData == nullptr);
    return (const uint32*)((uint64)flags.SecondaryData | (inlineMask & (uint64)flags.InlineData));
}

static inline void SeekSetBit(FSetBitIterator& it)
{
    const FAllocationBits& flags = *it.Array;
    const uint32* words = BitWords(flags);
    int32 lastWord = (flags.NumBits - 1) / 32;
    uint32 remaining = words[it.WordIndex] & it.UnvisitedBitMask;
    while (!remaining)
    {
        ++it.WordIndex;
        it.BaseBitIndex += 32;
        if (it.WordIndex > lastWord)
        {
            it.CurrentBitIndex = flags.NumBits;
            return;
        }
        it.UnvisitedBitMask = ~0u;
        remaining = words[it.WordIndex];
    }
    it.Mask = remaining & (0u - remaining);
    unsigned long bit;
    int32 leading = _BitScanReverse(&bit, it.Mask) ? 31 - bit : 32;
    it.CurrentBitIndex = it.BaseBitIndex + 31 - leading;
    if (it.CurrentBitIndex > flags.NumBits)
        it.CurrentBitIndex = flags.NumBits;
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

static inline FIndexIterator MakeIterator(const FIndexMap& map, const FSetBitIterator& bits)
{
    FIndexIterator it = { &map, bits };
    return it;
}

static inline void AssignString(FString& to, const FString& from)
{
    if (&to != &from)
    {
        int32 count = from.Text.Num;
        const wchar_t* data = from.Text.Data;
        int32 oldMax = to.Text.Max;
        to.Text.Num = count;
        if (!count && !oldMax)
            to.Text.Max = 0;
        else
        {
            FStringResize(&to.Text, count, oldMax);
            FMemoryMove(to.Text.Data, data, count * sizeof(wchar_t));
        }
    }
}

void ATS_Manager::CalcNextIndexBasedOnIndex()
{
    NextIndexGen = 0;
    FNameMap& names = *reinterpret_cast<FNameMap*>(EntrencesReverseIndex_raw);
    FreeIntStringMap(&names, 0);
    int32 size = names.HashSize;
    for (int32 i = 0; i < size; ++i)
        names.GetTypedHash(i) = FSetElementId(-1);
    if (reinterpret_cast<FIndexMap*>(EntrancesIndex_raw)->Num() < 1)
        return;

    FIndexMap& entrances = *reinterpret_cast<FIndexMap*>(EntrancesIndex_raw);
    FIndexIterator it = MakeIterator(entrances, MakeBitIterator(entrances.Flags, 0));
    FIndexIterator end = MakeIterator(entrances, MakeBitIterator(entrances.Flags, entrances.Flags.NumBits));
    while (it.Bits.CurrentBitIndex != end.Bits.CurrentBitIndex || it.Bits.Array != end.Bits.Array || it.Map != end.Map)
    {
        FIndexMap::FElement& entrance = it.Map->Elements.Data[it.Bits.CurrentBitIndex];
        if (entrance.Pair.Value > NextIndexGen)
            NextIndexGen = entrance.Pair.Value;
        if (!reinterpret_cast<FNameMap*>(EntrencesReverseIndex_raw)->Contains(entrance.Pair.Value))
        {
            FNamePair pair = { &entrance.Pair.Value, &entrance.Pair.Key };
            int32 id;
            Unknown_14045bbe0(&names, &id, &pair, nullptr);
        }
        else
            AssignString(reinterpret_cast<FNameMap*>(EntrencesReverseIndex_raw)->FindChecked(entrance.Pair.Value), entrance.Pair.Key);
        Advance(it.Bits);
    }
}
