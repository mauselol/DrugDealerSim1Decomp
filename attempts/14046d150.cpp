// address: 0x14046d150
// name: ATS_Manager::CalcNextIndexBasedOnIndex
// attempt: 311 of 958 bytes right, 180 of 268 instructions match
// uses: FindFirstSetBit = 0x14023f060
// uses: FStringResize = 0x140246870
// uses: Unknown_14045bbe0 = 0x14045bbe0
// uses: FreeIntStringMap = 0x140474730
// uses: FMemoryMove = 0x141e3e34a
#include "types/ATS_Manager.h"
#include <intrin.h>

void FindFirstSetBit(struct FSetBitIterator*);
void FreeIntStringMap(void*, int32);
void FStringResize(TArray<wchar_t>*, int32, int32);
void* FMemoryMove(void*, const void*, uint64);

namespace {
struct FIndexElements
{
    void* Data;
    int32 Num;
    int32 Max;
};

struct FIndexBits
{
    uint32 Inline[4];
    void* Secondary;
    int32 NumBits;
    int32 MaxBits;
};

struct FIndexHash
{
    int32 Inline;
    int32* Secondary;
    __forceinline int32* GetAllocation()
    {
        uint64 address = (uint64)Secondary;
        return (int32*)(address | (-(int64)!address & (uint64)&Inline));
    }
};

struct FIndexMap
{
    FIndexElements Elements;     // 0x0
    FIndexBits Bits;             // 0x10
    int32 FirstFreeIndex;                   // 0x30
    int32 NumFreeIndices;                   // 0x34
    FIndexHash Hash;             // 0x38
    int32 HashSize;                         // 0x48
};


struct FSetElementId
{
    int32 Index;
    __forceinline FSetElementId(int32 i) : Index(i) {}
    __forceinline bool IsValidId() const { return Index != -1; }
};

template<class Element>
static __forceinline FSetElementId FindId(FIndexMap& map, int32 key)
{
    if (map.Elements.Num != map.NumFreeIndices)
    {
        Element* data = (Element*)map.Elements.Data;
        for (FSetElementId id = map.Hash.GetAllocation()[key & (map.HashSize - 1)];
             id.IsValidId(); id = data[id.Index].HashNextId)
            if (data[id.Index].Key == key) return id;
    }
    return -1;
}

template<class Element>
static __forceinline Element* Find(FIndexMap& map, int32 key)
{
    FSetElementId id = FindId<Element>(map, key);
    return id.IsValidId() ? (Element*)map.Elements.Data + id.Index : nullptr;
}
}

struct FSetBitIterator
{
    int32 WordIndex;
    uint32 Mask;
    const FIndexBits* Array;
    uint32 UnvisitedBitMask;
    int32 CurrentBitIndex;
    int32 BaseBitIndex;
};


static inline void Advance(FSetBitIterator& it)
{
    it.UnvisitedBitMask &= ~it.Mask;
    FindFirstSetBit(&it);
}

static inline const uint32* BitWords(const FIndexBits& flags)
{
    uint64 inlineMask = 0ull - (flags.Secondary == nullptr);
    return (const uint32*)((uint64)flags.Secondary | (inlineMask & (uint64)flags.Inline));
}

static inline void SeekSetBit(FSetBitIterator& it)
{
    const FIndexBits& flags = *it.Array;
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

static __forceinline FSetBitIterator MakeBitIterator(const FIndexBits& flags, int32 start)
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

struct FIndexIterator
{
    const FIndexMap* Set;
    FSetBitIterator Bits;
};

static inline FIndexIterator MakeIterator(const FIndexMap& set, const FSetBitIterator& bits)
{
    FIndexIterator it = { &set, bits };
    return it;
}


struct FEntranceEntry { FString Name; int32 Index; int32 Padding; int32 HashNextId, HashIndex; };
struct FReverseEntry { int32 Key; FString Name; int32 HashNextId, HashIndex; };
struct FReversePair { const int32* Key; const FString* Name; };
void Unknown_14045bbe0(void*, int32*, const FReversePair*, bool*);

void ATS_Manager::CalcNextIndexBasedOnIndex()
{
    NextIndexGen = 0;
    auto& reverse = *(FIndexMap*)EntrencesReverseIndex_raw;
    FreeIntStringMap(&reverse, 0);
    int32 size = reverse.HashSize;
    for (int32 i = 0; i < size; ++i)
        reverse.Hash.GetAllocation()[i & (reverse.HashSize - 1)] = -1;
    auto& entrances = *(FIndexMap*)EntrancesIndex_raw;
    if (entrances.Elements.Num - entrances.NumFreeIndices < 1) return;
    FIndexIterator it = MakeIterator(entrances, MakeBitIterator(entrances.Bits, 0));
    FIndexIterator end = MakeIterator(entrances, MakeBitIterator(entrances.Bits, entrances.Bits.NumBits));
    while (it.Bits.CurrentBitIndex != end.Bits.CurrentBitIndex ||
           it.Bits.Array != end.Bits.Array || it.Set != end.Set)
    {
        auto& entry = ((FEntranceEntry*)it.Set->Elements.Data)[it.Bits.CurrentBitIndex];
        if (entry.Index > NextIndexGen) NextIndexGen = entry.Index;
        if (!FindId<FReverseEntry>(reverse, entry.Index).IsValidId())
        {
            FReversePair pair = { &entry.Index, &entry.Name };
            int32 id;
            Unknown_14045bbe0(&reverse, &id, &pair, nullptr);
        }
        else
        {
            FString& name = Find<FReverseEntry>(reverse, entry.Index)->Name;
            if (&name != &entry.Name)
            {
                int32 count = entry.Name.Text.Num;
                const wchar_t* data = entry.Name.Text.Data;
                int32 oldMax = name.Text.Max;
                name.Text.Num = count;
                if (!count && !oldMax) name.Text.Max = 0;
                else
                {
                    FStringResize(&name.Text, count, oldMax);
                    FMemoryMove(name.Text.Data, data, count * sizeof(wchar_t));
                }
            }
        }
        Advance(it.Bits);
    }
}
