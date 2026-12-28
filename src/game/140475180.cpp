// address: 0x140475180
// name: SubstanceFloatMapFindId
#include "core.h"

struct FSetElementId
{
    int32 Index;
};

struct FSubstanceFloatElement
{
    class AActiveSubstance* Key;
    float Value;
    int32 pad_0c;
    int32 HashNextId;
    int32 HashIndex;
};

struct FHashAllocation
{
    int32 InlineData;
    uint8 unknown_04[0x4];
    int32* SecondaryData;
};

struct FSubstanceFloatMap
{
    FSubstanceFloatElement* Data;
    int32 Num;
    uint8 unknown_0c[0x28];
    int32 NumFreeIndices;
    FHashAllocation Hash_;
    int32 HashSize;
};

static __forceinline uint32 HashCombine(uint32 A, uint32 C)
{
    uint32 B = 0x9e3779b9;
    A += B;

    A -= B; A -= C; A ^= (C >> 13);
    B -= C; B -= A; B ^= (A << 8);
    C -= A; C -= B; C ^= (B >> 13);
    A -= B; A -= C; A ^= (C >> 12);
    B -= C; B -= A; B ^= (A << 16);
    C -= A; C -= B; C ^= (B >> 5);
    A -= B; A -= C; A ^= (C >> 3);
    B -= C; B -= A; B ^= (A << 10);
    C -= A; C -= B; C ^= (B >> 15);

    return C;
}

static __forceinline uint32 PointerHash(const void* key)
{
    return HashCombine((uint32)((uint64)key >> 4), 0);
}

static __forceinline int32* GetAllocation(const FHashAllocation& hash)
{
    uint64 intA = reinterpret_cast<uint64>(hash.SecondaryData);
    uint64 maskB = -static_cast<int64>(!intA);
    return reinterpret_cast<int32*>(intA | (maskB & reinterpret_cast<uint64>(&hash.InlineData)));
}

static __forceinline int32 GetTypedHash(const FSubstanceFloatMap* map, int32 hashIndex)
{
    return GetAllocation(map->Hash_)[hashIndex & ((int64)map->HashSize - 1)];
}

FSetElementId* SubstanceFloatMapFindId(const void* mapPtr, FSetElementId* outId, class AActiveSubstance* key)
{
    const FSubstanceFloatMap* map = (const FSubstanceFloatMap*)mapPtr;
    if (map->Num - map->NumFreeIndices)
    {
        for (int32 i = GetTypedHash(map, PointerHash(key)); i != -1; i = map->Data[i].HashNextId)
        {
            if (map->Data[i].Key == key)
            {
                outId->Index = i;
                return outId;
            }
        }
    }
    outId->Index = -1;
    return outId;
}
