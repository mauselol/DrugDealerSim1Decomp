// address: 0x140489e50
// name: Unknown_140489e50
// Removes a key from a TSet<int32> and returns how many were removed.
// uses: Unknown_14037a610 = 0x14037a610
#include "core.h"

struct FHashAllocator
{
    int32 Inline;
    int32 unknown_4;
    int32* Secondary;
};

static inline int32* GetData(const FHashAllocator& hash)
{
    return (int32*)((uint64)hash.Secondary | (-(int64)!hash.Secondary & (uint64)&hash.Inline));
}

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

void Unknown_14037a610(FIntSet* set, int32 index, int32 count);

static inline int32& GetTypedHash(const FIntSet& set, int32 hash)
{
    return GetData(set.Hash)[hash & ((int64)set.HashSize - 1)];
}

int32 Unknown_140489e50(FIntSet* set, int32 key)
{
    int32 removed = 0;
    if (set->Num - set->NumFreeIndices != 0)
    {
        for (int32 id = GetTypedHash(*set, key); id != -1; id = set->Elements[id].NextId)
        {
            FIntSet::FElement& element = set->Elements[id];
            if (element.Value == key)
            {
                for (int32* next = &GetTypedHash(*set, element.HashIndex); *next != -1; next = &set->Elements[*next].NextId)
                {
                    if (*next == id)
                    {
                        *next = element.NextId;
                        break;
                    }
                }
                Unknown_14037a610(set, id, 1);
                removed = 1;
                break;
            }
        }
    }
    return removed;
}
