// address: 0x1404745f0
// name: sub_1404745f0
// attempt: 210 of 213 bytes right, 65 of 66 instructions match
// uses: FreeStringIntMap = 0x14029e4d0
// uses: Unknown_1402a3f20 = 0x1402a3f20
#include <intrin.h>
#include "core.h"

void FreeStringIntMap(void* map, int32 value);
void Unknown_1402a3f20(void* map);

static inline uint32 CountLeadingZeros(uint32 value)
{
    unsigned long index;
    if (!_BitScanReverse(&index, value))
        return 32;
    return 31 - index;
}

static inline uint32 CeilLogTwo(uint32 value)
{
    int32 bitmask = (int32)(CountLeadingZeros(value) << 26) >> 31;
    return (32 - CountLeadingZeros(value - 1)) & ~bitmask;
}

static inline uint32 RoundUpToPowerOfTwo(uint32 value)
{
    return 1 << CeilLogTwo(value);
}

struct FHashBuckets
{
    int32 Inline[2];
    int32* Secondary;

};

static inline int32* IfAThenAElseB(int32* a, int32* b)
{
    uint64 maskB = 0 - (uint64)(!a);
    return (int32*)((uint64)a | (maskB & (uint64)b));
}

static inline int32 GetNumberOfHashBuckets(int32 num)
{
    if ((uint32)num >= 4)
        return RoundUpToPowerOfTwo((uint32)num / 2 + 8);
    return 1;
}

static inline bool ShouldRehash(int32 expected, const int32& hashSize, int32 desired)
{
    return expected > 0 && (!hashSize || hashSize < desired || hashSize > desired);
}

static inline int32* GetAllocation(FHashBuckets* hash)
{
    return IfAThenAElseB(hash->Secondary, (int32*)hash);
}

void sub_1404745f0(void* map, int32 expected)
{
    uint8* raw = (uint8*)map;
    FreeStringIntMap(map, expected);
    int32 desired = GetNumberOfHashBuckets(expected);
    int32& hashSize = *(int32*)(raw + 0x48);
    if (ShouldRehash(expected, hashSize, desired))
    {
        hashSize = desired;
        Unknown_1402a3f20(map);
    }
    else
    {
        for (int32 i = 0, count = hashSize; i < count; ++i)
            GetAllocation((FHashBuckets*)(raw + 0x38))[i & (hashSize - 1)] = -1;
    }
}
