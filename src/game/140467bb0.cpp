// address: 0x140467bb0
// name: ABU_UpgradeLineActor_DeletingDestructor
// uses: FMemoryFree = 0x1404ec100
// uses: Unknown_1402b1ce0 = 0x1402b1ce0
// uses: sub_140465840 = 0x140465840
#include "core.h"

struct FEntry;

struct Unknown_140467bb0_This {
    uint8 unknown_000[0x330];
    void* field_330;
    uint8 unknown_338[0x358 - 0x338];
    TArray<FEntry> field_358;
    uint8 unknown_368[0x10];
};

extern void FMemoryFree(void*);
extern void Unknown_1402b1ce0(void*);
extern void sub_140465840(TArray<FEntry>* arr);

Unknown_140467bb0_This* ABU_UpgradeLineActor_DeletingDestructor(Unknown_140467bb0_This* aThis, int32 aFlag)
{
    sub_140465840(&aThis->field_358);
    void* ptr = aThis->field_330;
    if (ptr)
        FMemoryFree(ptr);
    Unknown_1402b1ce0(aThis);
    if (aFlag & 1)
        FMemoryFree(aThis);
    return aThis;
}
