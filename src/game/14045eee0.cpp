// address: 0x14045eee0
// name: ABU_UpgradeLineActor_Constructor
// uses: FMemoryFree = 0x1404ec100
// uses: Unknown_141174200 = 0x141174200
// uses: VTable_141fa36d8 = 0x141fa36d8
#include "types/ABU_UpgradeLineActor.h"

struct FSetElements
{
    uint8* Data;                                                // 0x0
    int32 Num;                                                  // 0x8
    int32 Max;                                                  // 0xc
    FAllocationBits Flags;
    int32 FirstFreeIndex;                                       // 0x30
    int32 NumFreeIndices;                                       // 0x34
};

struct FSetLayout
{
    FSetElements Elements;
    FSetHashBuckets Hash;
    int32 HashSize;
};

void* Unknown_141174200(void* self);
extern char VTable_141fa36d8;
void FMemoryFree(void* ptr);
void DestroySetElements(FSetElements* elements);

// The containers below follow Unreal's own constructors, which the compiler inlined here.
template <class T>
static inline void ConstructArray(TArray<T>& list)
{
    list.Data = nullptr;
    list.Num = 0;
    list.Max = 0;
}

template <class T>
static inline void MoveArray(TArray<T>& to, TArray<T>& from)
{
    if (to.Data)
        FMemoryFree(to.Data);
    to.Data = from.Data;
    to.Num = from.Num;
    to.Max = from.Max;
    ConstructArray(from);
}

// list = TArray<...>()
template <class T>
static inline void ResetArray(TArray<T>& list)
{
    TArray<T> empty;
    ConstructArray(empty);
    if (&list != &empty)
        MoveArray(list, empty);
}

static inline void DestroySet(FSetLayout& set)
{
    set.HashSize = 0;
    if (set.Hash.Secondary)
        FMemoryFree(set.Hash.Secondary);
    DestroySetElements(&set.Elements);
}

static inline void DestroyItem(FBU_ObjectsToDetailsBridge& bridge)
{
    DestroySet(reinterpret_cast<FSetLayout&>(bridge.UpgradeDetails_raw));
    DestroySet(reinterpret_cast<FSetLayout&>(bridge.TargetStaticMeshes_raw));
}

// list = TArray<...>() for items that own memory. The list is still empty here, so the compiler removes the loop.
template <class T>
static inline void ResetItems(TArray<T>& list)
{
    TArray<T> empty;
    ConstructArray(empty);
    if (&list != &empty)
    {
        T* item = list.Data;
        for (int32 count = list.Num; count != 0; --count)
        {
            DestroyItem(*item);
            ++item;
        }
        MoveArray(list, empty);
    }
}

ABU_UpgradeLineActor* ABU_UpgradeLineActor_Constructor(ABU_UpgradeLineActor* self)
{
    Unknown_141174200(self);
    // The vtable of the parent AActor is not exposed by the class header.
    *(void**)self = &VTable_141fa36d8;

    self->CurrentLevel = 0;
    self->seenMaxLevel = 0;
    ConstructArray(self->SaveSpace);
    self->MaxLevel = 0;
    self->MaxLevelAutoAdaptAfterLoad = true;
    self->IsMainUpgradeLine = false;
    self->BuildingUpgradeManagerPtr = nullptr;
    self->MainLineLevelRequirement = 0;
    ConstructArray(self->UpgradesSettings);
    // PrimaryActorTick.bCanEverTick in the inherited part of the actor.
    self->tickFlags &= ~2;

    ResetItems(self->UpgradesSettings);
    ResetArray(self->SaveSpace);
    return self;
}
