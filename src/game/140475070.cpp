// address: 0x140475070
// name: Unknown_PointerMap::Unknown_140475070
#include "core.h"

struct FSetElementId
{
    int32 Index;
};

struct FPointerElement
{
    const void* Key;
    int32 HashNextId;
    int32 HashIndex;
};

static __forceinline uint32 HashCombine(uint32 a, uint32 c)
{
    uint32 b = 0x9e3779b9;
    a += b;
    a -= b; a -= c; a ^= (c >> 13);
    b -= c; b -= a; b ^= (a << 8);
    c -= a; c -= b; c ^= (b >> 13);
    a -= b; a -= c; a ^= (c >> 12);
    b -= c; b -= a; b ^= (a << 16);
    c -= a; c -= b; c ^= (b >> 5);
    a -= b; a -= c; a ^= (c >> 3);
    b -= c; b -= a; b ^= (a << 10);
    c -= a; c -= b; c ^= (b >> 15);
    return c;
}

static inline int32* IfAThenAElseB(int32* a, int32* b)
{
    uint64 maskB = 0 - (uint64)(!a);
    return (int32*)((uint64)a | (maskB & (uint64)b));
}

struct FHashBuckets
{
    int32 Inline[2];
    int32* Secondary;
};

static inline int32 GetBucket(FHashBuckets& hash, uint32 keyHash, int32 size)
{
    return IfAThenAElseB(hash.Secondary, hash.Inline)[(int64)(int32)keyHash & ((int64)size - 1)];
}

static inline bool SameCount(int32 num, int32 numFree)
{
    return num - numFree == 0;
}

struct Unknown_PointerMap
{
    FPointerElement* Data;
    int32 Num;
    uint8 unknown_00c[0x28];
    int32 NumFreeIndices;
    FHashBuckets Hash;
    int32 HashSize;

    FSetElementId Unknown_140475070(const void* key);
};

FSetElementId Unknown_PointerMap::Unknown_140475070(const void* key)
{
    if (!SameCount(Num, NumFreeIndices))
    {
        for (int32 i = GetBucket(Hash, HashCombine((uint32)((uint64)key >> 4), 0), HashSize); i != -1; i = Data[i].HashNextId)
        {
            if (Data[i].Key == key)
                return FSetElementId{ i };
        }
    }
    return FSetElementId{ -1 };
}
