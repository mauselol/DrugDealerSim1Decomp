// address: 0x1404660f0
// name: ATS_Manager_Destructor
// uses: Unknown_1402b1ce0 = 0x1402b1ce0
// uses: FMemoryFree = 0x1404ec100
// uses: FreeUpgradeList = 0x1404659d0
// uses: FreeConnectionList = 0x140465960
// uses: FreeUpgradeIndex = 0x14043dea0
// uses: FreeStringIntMap = 0x14029e4d0
// uses: FreeIntStringMap = 0x140474730
// uses: DestroyEffectSetElements = 0x140465c80
#include "types/ATS_Manager.h"

struct EffectSet
{
    uint8 Elements[0x38];
    int32 InlineHash;
    int32* Hash;
    int32 HashSize;
};

void Unknown_1402b1ce0(void* self);
void FMemoryFree(void* ptr);
void FreeUpgradeList(TArray<FTS_ConnectionWorkUpgrade>& list);
void FreeConnectionList(TArray<FTS_ConnectionData>* list);
void FreeUpgradeIndex(void* map);
void FreeStringIntMap(void* map, int32 value);
void FreeIntStringMap(void* map, int32 value);
void DestroyEffectSetElements(void* elements);

static inline void ClearSet(EffectSet* set)
{
    *(volatile int32*)&set->HashSize = 0;
    int32* hash = *(int32* volatile*)&set->Hash;
    if (hash)
        FMemoryFree(hash);
    DestroyEffectSetElements(set->Elements);
}

void ATS_Manager_Destructor(void* self)
{
    uint8* raw = reinterpret_cast<uint8*>(self);
    if (*(void**)(raw + 0x620)) FMemoryFree(*(void**)(raw + 0x620));
    if (*(void**)(raw + 0x610)) FMemoryFree(*(void**)(raw + 0x610));
    if (*(void**)(raw + 0x5d0)) FMemoryFree(*(void**)(raw + 0x5d0));
    if (*(void**)(raw + 0x5b8)) FMemoryFree(*(void**)(raw + 0x5b8));
    if (*(void**)(raw + 0x5a8)) FMemoryFree(*(void**)(raw + 0x5a8));

    *(volatile int32*)(raw + 0x548) = 0;
    void* hash = *(void* volatile*)(raw + 0x540);
    if (hash) FMemoryFree(hash);
    FreeUpgradeIndex(raw + 0x500);
    ATS_Manager* manager = reinterpret_cast<ATS_Manager*>(self);
    FreeUpgradeList(manager->AvailableConnectionUpgrades);
    FreeConnectionList(&manager->EntConnections);
    ClearSet(reinterpret_cast<EffectSet*>(raw + 0x490));

    if (*(void**)(raw + 0x480)) FMemoryFree(*(void**)(raw + 0x480));
    if (*(void**)(raw + 0x470)) FMemoryFree(*(void**)(raw + 0x470));
    if (*(void**)(raw + 0x460)) FMemoryFree(*(void**)(raw + 0x460));
    if (*(void**)(raw + 0x450)) FMemoryFree(*(void**)(raw + 0x450));
    if (*(void**)(raw + 0x438)) FMemoryFree(*(void**)(raw + 0x438));

    int32 count = *(int32*)(raw + 0x428);
    uint8* element = *(uint8* volatile*)(raw + 0x420);
    if (count)
    {
        element += 0x10;
        do
        {
            if (*(void**)element) FMemoryFree(*(void**)element);
            element += 0x28;
            --count;
        } while (count);
    }
    if (*(void**)(raw + 0x420)) FMemoryFree(*(void**)(raw + 0x420));

    *(volatile int32*)(raw + 0x418) = 0;
    hash = *(void* volatile*)(raw + 0x410);
    if (hash) FMemoryFree(hash);
    FreeIntStringMap(raw + 0x3d0, 0);
    if (*(void**)(raw + 0x3f0)) FMemoryFree(*(void**)(raw + 0x3f0));
    if (*(void**)(raw + 0x3d0)) FMemoryFree(*(void**)(raw + 0x3d0));

    *(volatile int32*)(raw + 0x3c0) = 0;
    hash = *(void* volatile*)(raw + 0x3b8);
    if (hash) FMemoryFree(hash);
    FreeStringIntMap(raw + 0x378, 0);
    if (*(void**)(raw + 0x398)) FMemoryFree(*(void**)(raw + 0x398));
    if (*(void**)(raw + 0x378)) FMemoryFree(*(void**)(raw + 0x378));

    *(volatile int32*)(raw + 0x370) = 0;
    hash = *(void* volatile*)(raw + 0x368);
    if (hash) FMemoryFree(hash);
    FreeStringIntMap(raw + 0x328, 0);
    if (*(void**)(raw + 0x348)) FMemoryFree(*(void**)(raw + 0x348));
    if (*(void**)(raw + 0x328)) FMemoryFree(*(void**)(raw + 0x328));

    Unknown_1402b1ce0(self);
}
