// address: 0x14045eee0
// name: ABU_UpgradeLineActor_Constructor
// attempt: 134 of 168 bytes right, 37 of 41 instructions match
// uses: Unknown_141174200 = 0x141174200
// uses: VTable_141fa36d8 = 0x141fa36d8
// uses: FMemoryFree = 0x1404ec100
#include "types/ABU_UpgradeLineActor.h"

void Unknown_141174200(void* self);
void FMemoryFree(void* ptr);
extern uint64 VTable_141fa36d8;

template<class T>
static inline void AssignArray(TArray<T>& to, const TArray<T>& from)
{
    if (&to != &from)
    {
        if (to.Data)
            FMemoryFree(to.Data);
        to.Data = from.Data;
        to.Num = from.Num;
        to.Max = from.Max;
    }
}

ABU_UpgradeLineActor* ABU_UpgradeLineActor_Constructor(ABU_UpgradeLineActor* self)
{
    Unknown_141174200(self);
    *(uint8*)((uint8*)self + 0x34) &= 0xfd;
    *(void**)self = &VTable_141fa36d8;
    TArray<float> emptySaveSpace = {};
    TArray<FBU_ObjectsToDetailsBridge> emptyUpgrades = {};
    TArray<float>& saveSpace = self->SaveSpace;
    TArray<FBU_ObjectsToDetailsBridge>& upgrades = self->UpgradesSettings;
    self->CurrentLevel = 0;
    self->seenMaxLevel = 0;
    self->MaxLevel = 0;
    saveSpace.Data = 0;
    saveSpace.Num = 0;
    saveSpace.Max = 0;
    self->MaxLevelAutoAdaptAfterLoad = true;
    self->IsMainUpgradeLine = false;
    self->BuildingUpgradeManagerPtr = 0;
    upgrades.Data = 0;
    upgrades.Num = 0;
    upgrades.Max = 0;
    self->MainLineLevelRequirement = 0;
    AssignArray(upgrades, emptyUpgrades);
    AssignArray(saveSpace, emptySaveSpace);
    return self;
}
