// address: 0x140489f40
// name: SubstanceFloatMapRemove
// attempt: 45 of 349 bytes right, 71 of 107 instructions match
// The name is ours, from another solved file, not the game's.
// uses: Unknown_14048a160 = 0x14048a160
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
    FSetElementId HashNextId;
    int32 HashIndex;
};

struct FHashAllocation
{
    FSetElementId InlineData;
    uint8 unknown_04[0x4];
    FSetElementId* SecondaryData;
};

struct FSparseSlots;
void Unknown_14048a160(FSparseSlots* array, int32 index, int32 count);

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

struct FSubstanceFloatMap
{
    TArray<FSubstanceFloatElement> Elements;
    uint8 unknown_10[0x20];
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    FHashAllocation Hash_;
    int32 HashSize;
};

static __forceinline FSetElementId* GetAllocation(FHashAllocation& hash)
{
    uint64 intA = reinterpret_cast<uint64>(hash.SecondaryData);
    uint64 maskB = -static_cast<int64>(!intA);
    return reinterpret_cast<FSetElementId*>(intA | (maskB & reinterpret_cast<uint64>(&hash.InlineData)));
}

static __forceinline FSetElementId& GetTypedHash(FSubstanceFloatMap* map, int32 hashIndex)
{
    return GetAllocation(map->Hash_)[hashIndex & ((int64)map->HashSize - 1)];
}

static __forceinline void RemoveById(FSubstanceFloatMap* map, int32 id)
{
    for (FSetElementId* next = &GetTypedHash(map, map->Elements.Data[id].HashIndex); next->Index != -1;
         next = &map->Elements.Data[next->Index].HashNextId)
    {
        if (next->Index == id)
        {
            *next = map->Elements.Data[id].HashNextId;
            break;
        }
    }
    Unknown_14048a160((FSparseSlots*)map, id, 1);
}

int32 SubstanceFloatMapRemove(void* mapPtr, class AActiveSubstance* key)
{
    FSubstanceFloatMap* map = (FSubstanceFloatMap*)mapPtr;
    if (map->Elements.Num != map->NumFreeIndices)
    {
        for (int32 i = GetTypedHash(map, HashCombine((uint32)((uint64)key >> 4), 0)).Index; i != -1;
             i = map->Elements.Data[i].HashNextId.Index)
        {
            if (map->Elements.Data[i].Key == key)
            {
                RemoveById(map, i);
                return 1;
            }
        }
    }
    return 0;
}
