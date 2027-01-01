// address: 0x1404940c0
// name: ATS_Manager::ValidateIndex
// attempt: 74 of 3200 bytes right, 219 of 882 instructions match
// uses: StrihashDeprecated = 0x14023a210
// uses: Unknown_14023e6e0 = 0x14023e6e0
// uses: FindFirstSetBit = 0x14023f060
// uses: FStringResize = 0x140246870
// uses: Unknown_1402469e0 = 0x1402469e0
// uses: FCString_Stricmp = 0x1402e0990
// uses: BitArrayAdd = 0x1402e1e20
// uses: FMemoryFree = 0x1404ec100
// uses: FMemory_Realloc = 0x1404f8bd0
// uses: FNameToString = 0x1405cb260
// uses: FMemory_Memcpy = 0x141e3e33e
// uses: FMemoryMove = 0x141e3e34a
#include "types/FSetBitIterator.h"
#include "types/ATS_Manager.h"
#include <intrin.h>

uint32 StrihashDeprecated(const wchar_t* text);
void Unknown_14023e6e0(void* set, int32 slack);
void FindFirstSetBit(FSetBitIterator* it);
void FStringResize(TArray<wchar_t>* arr, int32 newNum, int32 oldMax);
void Unknown_1402469e0(void* arr, int32 prevNum);
int32 FCString_Stricmp(const wchar_t* a, const wchar_t* b);
void BitArrayAdd(FAllocationBits* bits, bool value);
void FMemoryFree(void* ptr);
void* FMemory_Realloc(void* ptr, uint64 size, uint32 alignment);
FString* FNameToString(const FName* name, FString* out);
void FMemory_Memcpy(void* dst, const void* src, uint64 size);
void* FMemoryMove(void* dst, const void* src, uint64 size);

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

struct FActorSet
{
    struct FElement
    {
        uint8* Actor;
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
};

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
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    int32 InlineHash;
    int32* SecondaryHash;
    int32 HashSize;
};

struct FStringSet
{
    struct FElement
    {
        FString Value;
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

    __forceinline int32* GetHash()
    {
        uint64 a = (uint64)SecondaryHash;
        return (int32*)(a | (-(int64)!a & (uint64)&InlineHash));
    }

    __forceinline int32 FindId(const FString& key)
    {
        if (Elements.Num - NumFreeIndices)
        {
            uint32 h = StrihashDeprecated(Text(key));
            for (int32 id = GetHash()[h & ((int64)HashSize - 1)]; id != -1;
                 id = Elements.Data[id].HashNextId)
            {
                if (FCString_Stricmp(Text(Elements.Data[id].Value), Text(key)) == 0)
                    return id;
            }
        }
        return -1;
    }

    __forceinline void Emplace(const FString& key)
    {
        int32 id;
        if (NumFreeIndices)
        {
            id = FirstFreeIndex;
            int32 nextFree = Elements.Data[id].HashNextId;
            --NumFreeIndices;
            FirstFreeIndex = nextFree;
            if (NumFreeIndices)
                Elements.Data[nextFree].HashIndex = -1;
        }
        else
        {
            id = Elements.Num;
            int32 newNum = id + 1;
            Elements.Num = newNum;
            if (newNum > Elements.Max)
                Unknown_1402469e0(&Elements, id);
            BitArrayAdd(&AllocationFlags, false);
        }

        uint32* words = (uint32*)((uint64)AllocationFlags.SecondaryData | (-(int64)!AllocationFlags.SecondaryData & (uint64)AllocationFlags.InlineData));
        words[id >> 5] |= 1u << (id & 31);

        FElement* elem = Elements.Data + id;
        if (elem)
        {
            elem->Value.Text.Data = nullptr;
            int32 len = key.Text.Num;
            elem->Value.Text.Num = len;
            if (len == 0)
            {
                elem->Value.Text.Max = 0;
            }
            else
            {
                FStringResize(&elem->Value.Text, len, 0);
                FMemoryMove(elem->Value.Text.Data, key.Text.Data, (uint64)len * 2);
            }
            elem->HashNextId = -1;
        }

        int32 count = Elements.Num - NumFreeIndices;
        if (count == 1)
        {
            // Fall through to rehash check
        }
        else if (count != 0)
        {
            int32 existing = FindId(elem->Value);
            if (existing != -1)
            {
                FElement* dst = Elements.Data + existing;
                if (dst->Value.Text.Data)
                    FMemoryFree(dst->Value.Text.Data);
                FMemory_Memcpy(dst, elem, 0x10);
                int32 prevFree = FirstFreeIndex;
                int32 prevCount = NumFreeIndices;
                if (prevCount)
                    Elements.Data[prevFree].HashIndex = id;
                elem->HashIndex = -1;
                elem->HashNextId = prevCount > 0 ? prevFree : -1;
                NumFreeIndices = prevCount + 1;
                FirstFreeIndex = id;
                words[id >> 5] &= ~(1u << (id & 31));
                return;
            }
        }

        int32 total = Elements.Num - NumFreeIndices;
        int32 desiredBuckets = 1;
        if ((uint32)total >= 4)
        {
            uint32 n = ((uint32)total >> 1) + 8;
            unsigned long b1, b2;
            _BitScanReverse(&b1, n);
            _BitScanReverse(&b2, n - 1);
            uint32 shift = 32 - (31 - b2);
            if ((31 - b1) != (31 - b2))
                shift = 0;
            desiredBuckets = 1 << shift;
        }

        if (total > 0 && (HashSize == 0 || HashSize < desiredBuckets))
        {
            HashSize = desiredBuckets;
            if (SecondaryHash)
                SecondaryHash = (int32*)FMemory_Realloc(SecondaryHash, 0, 0);
            if (HashSize)
            {
                if (HashSize > 1)
                    SecondaryHash = (int32*)FMemory_Realloc(SecondaryHash, (uint64)HashSize * 4, 0);
                else if (SecondaryHash)
                    SecondaryHash = (int32*)FMemory_Realloc(SecondaryHash, 0, 0);

                for (int32 i = 0; i < HashSize; ++i)
                    GetHash()[i & (HashSize - 1)] = -1;

                const FAllocationBits& flags = AllocationFlags;
                const uint32* w = (const uint32*)((uint64)flags.SecondaryData | (-(int64)!flags.SecondaryData & (uint64)flags.InlineData));
                int32 num = flags.NumBits;
                FSetBitIterator it;
                it.WordIndex = 0;
                it.Mask = 1;
                it.Array = &flags;
                it.UnvisitedBitMask = ~0u;
                it.CurrentBitIndex = -1;
                it.BaseBitIndex = 0;
                if (num)
                {
                    int32 lastWord = (num - 1) / 32;
                    uint32 rem = w[0];
                    while (!rem)
                    {
                        ++it.WordIndex;
                        it.BaseBitIndex += 32;
                        if (it.WordIndex > lastWord)
                        {
                            it.CurrentBitIndex = num;
                            goto rehash_loop_start;
                        }
                        rem = w[it.WordIndex];
                    }
                    it.Mask = rem & (0u - rem);
                    unsigned long bit;
                    int32 lead = _BitScanReverse(&bit, it.Mask) ? 31 - bit : 32;
                    it.CurrentBitIndex = it.BaseBitIndex + 31 - lead;
                    if (it.CurrentBitIndex > num)
                        it.CurrentBitIndex = num;
                }
                else
                {
                    it.CurrentBitIndex = 0;
                }

            rehash_loop_start:
                while (it.CurrentBitIndex < AllocationFlags.NumBits)
                {
                    int32 curIdx = it.CurrentBitIndex;
                    FElement* e = Elements.Data + curIdx;
                    int32 bucket = (int32)(StrihashDeprecated(Text(e->Value)) & (HashSize - 1));
                    e->HashIndex = bucket;
                    e->HashNextId = GetHash()[bucket];
                    GetHash()[bucket] = curIdx;
                    it.UnvisitedBitMask &= ~it.Mask;
                    FindFirstSetBit(&it);
                }
            }
            return;
        }

        int32 bucket = (int32)(StrihashDeprecated(Text(elem->Value)) & (HashSize - 1));
        elem->HashIndex = bucket;
        elem->HashNextId = GetHash()[bucket];
        GetHash()[bucket] = id;
    }
};

static __forceinline void SeekSetBit(FSetBitIterator& it)
{
    const FAllocationBits& flags = *it.Array;
    const uint32* words = (const uint32*)((uint64)flags.SecondaryData | (-(int64)!flags.SecondaryData & (uint64)flags.InlineData));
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
}

bool ATS_Manager::ValidateIndex()
{
    bool valid = true;
    FStringSet names;
    names.Elements.Data = nullptr;
    names.Elements.Num = 0;
    names.Elements.Max = 0;
    names.AllocationFlags.SecondaryData = nullptr;
    names.AllocationFlags.NumBits = 0;
    names.AllocationFlags.MaxBits = 0;
    names.FirstFreeIndex = -1;
    names.NumFreeIndices = 0;
    names.SecondaryHash = nullptr;
    names.HashSize = 0;

    FActorSet& userEnts = *reinterpret_cast<FActorSet*>(MapUserEntrences_raw);
    if (userEnts.Elements.Num - userEnts.NumFreeIndices >= 1)
    {
        FSetBitIterator it = MakeBitIterator(userEnts.AllocationFlags, 0);
        FSetBitIterator endIt = MakeBitIterator(userEnts.AllocationFlags, userEnts.AllocationFlags.NumBits);
        while (it.CurrentBitIndex != endIt.CurrentBitIndex || it.Array != endIt.Array)
        {
            uint8* actor = userEnts.Elements.Data[it.CurrentBitIndex].Actor;
            FString name;
            FNameToString(reinterpret_cast<const FName*>(actor + 0x18), &name);
            if (names.FindId(name) == -1)
                names.Emplace(name);
            if (name.Text.Data)
                FMemoryFree(name.Text.Data);
            it.UnvisitedBitMask &= ~it.Mask;
            FindFirstSetBit(&it);
        }
    }

    FStringIndexMap& entData = *reinterpret_cast<FStringIndexMap*>(EntDataIndex_raw);
    if (entData.Elements.Num - entData.NumFreeIndices >= 1)
    {
        FSetBitIterator it = MakeBitIterator(entData.AllocationFlags, 0);
        FSetBitIterator endIt = MakeBitIterator(entData.AllocationFlags, entData.AllocationFlags.NumBits);
        while (it.CurrentBitIndex != endIt.CurrentBitIndex || it.Array != endIt.Array)
        {
            const FString& srcKey = entData.Elements.Data[it.CurrentBitIndex].Pair.Key;
            FString key;
            key.Text.Data = nullptr;
            int32 len = srcKey.Text.Num;
            key.Text.Num = len;
            if (len == 0)
            {
                key.Text.Max = 0;
            }
            else
            {
                FStringResize(&key.Text, len, 0);
                FMemoryMove(key.Text.Data, srcKey.Text.Data, (uint64)len * 2);
            }
            if (names.FindId(key) == -1)
                valid = false;
            if (key.Text.Data)
                FMemoryFree(key.Text.Data);
            it.UnvisitedBitMask &= ~it.Mask;
            FindFirstSetBit(&it);
        }
    }

    names.HashSize = 0;
    if (names.SecondaryHash)
        FMemoryFree(names.SecondaryHash);
    Unknown_14023e6e0(&names, 0);
    if (names.AllocationFlags.SecondaryData)
        FMemoryFree(names.AllocationFlags.SecondaryData);
    if (names.Elements.Data)
        FMemoryFree(names.Elements.Data);

    return valid;
}
