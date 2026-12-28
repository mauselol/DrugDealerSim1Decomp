// address: 0x140469550
// name: ABU_ManagerActor::BeginPlay
// Name is a guess: Super-style call first, ends by calling PrepareDataForUse.
// uses: Unknown_141178e40 = 0x141178e40
// uses: sub_1404748d0 = 0x1404748d0
// uses: FreeStringIntMap = 0x14029e4d0
// uses: TArrayIntResizeTo = 0x14027eef0
// uses: ABU_ManagerActor::PrepareDataForUse = 0x140484170
#include "types/ABU_ManagerActor.h"

struct FSetElementId
{
    int32 Index;
};

// The bucket array of a TSet: one inline bucket or a heap pointer.
struct FHashAllocator
{
    FSetElementId Inline;
    uint8 unknown_004[0x4];
    FSetElementId* Secondary;
};

static inline FSetElementId* GetAllocation(FHashAllocator* hash)
{
        uint64 inlineMask = 0ull - (hash->Secondary == nullptr);
        auto secondaryValue = hash->Secondary;
        return (FSetElementId*)((uint64)secondaryValue | (inlineMask & (uint64)&hash->Inline));
}

struct FSetHash
{
    uint8 unknown_000[0x38];
    FHashAllocator Hash;
    int32 HashSize;
};
void Unknown_141178e40(void* self);
void sub_1404748d0(void* map, int32 slack);
void FreeStringIntMap(void* map, int32 slack);
void TArrayIntResizeTo(void* list, int32 newMax);

static inline FSetElementId& Bucket(FSetHash* set, int32 i)
{
    return GetAllocation(&set->Hash)[i & (set->HashSize - 1)];
}

static inline void ClearHash(FSetHash* set)
{
    for (int32 i = 0, count = set->HashSize; i < count; ++i)
        Bucket(set, i).Index = -1;
}

static inline void EmptyList(TArray<float>* list)
{
    list->Num = 0;
    if (list->Max != 0)
        TArrayIntResizeTo(list, 0);
}

static inline void EmptyNameIndex(void* map)
{
    FSetHash* set = (FSetHash*)map;
    sub_1404748d0(map, 0);
    ClearHash(set);
}

static inline void EmptySeen(void* map)
{
    FSetHash* set = (FSetHash*)map;
    FreeStringIntMap(map, 0);
    ClearHash(set);
}

void ABU_ManagerActor::BeginPlay()
{
    Unknown_141178e40(this);
    EmptyNameIndex(LineNameIndex_raw);
    EmptySeen(SeenUpgrades_raw);
    EmptyList(&SaveSpace);
    PrepareDataForUse();
}
