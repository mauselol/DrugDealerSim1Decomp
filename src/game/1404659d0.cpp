// address: 0x1404659d0
// name: FreeUpgradeList
// The name is ours, from another solved file, not the game's.
// uses: DestroySetElements = 0x140465c10
// uses: FMemoryFree = 0x1404ec100
#include "types/FTS_ConnectionWorkUpgrade.h"

void DestroySetElements(void* elements);
void FMemoryFree(void* ptr);

struct FHashAllocation
{
    int32 Inline;
    int32* Secondary;
};

// The shared upgrade layout stores its TSet<int32> as raw storage.
struct FConnectionIndexSet
{
    uint8 Elements[0x38];
    FHashAllocation Hash;
    int32 HashSize;
};

static inline void FreeHash(FHashAllocation& hash)
{
    if (hash.Secondary)
        FMemoryFree(hash.Secondary);
}

static inline void DestroyConnections(FConnectionIndexSet& set)
{
    set.HashSize = 0;
    FreeHash(set.Hash);
    DestroySetElements(set.Elements);
}
static inline void DestroyUpgrade(FTS_ConnectionWorkUpgrade& upgrade)
{
    DestroyConnections(*reinterpret_cast<FConnectionIndexSet*>(upgrade.WorkingInConnections_raw));
    if (upgrade.UpgradeName.Text.Data)
        FMemoryFree(upgrade.UpgradeName.Text.Data);
}
void FreeUpgradeList(TArray<FTS_ConnectionWorkUpgrade>& list)
{
    FTS_ConnectionWorkUpgrade* upgrade = list.Data;
    for (int32 count = list.Num; count != 0; --count, ++upgrade)
        DestroyUpgrade(*upgrade);
    if (list.Data)
        FMemoryFree(list.Data);
}
