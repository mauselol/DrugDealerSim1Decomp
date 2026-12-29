// address: 0x140467b60
// name: ABU_UpgradeDetails_DeletingDestructor
// uses: FMemoryFree = 0x1404ec100
// uses: Unknown_1402b1ce0 = 0x1402b1ce0
#include "core.h"

struct Unknown_140467b60_This {
    uint8 unknown_000[0x328];
    void* field_328;   // 0x328: pointer freed by this function
};

extern void FMemoryFree(void*);
extern void Unknown_1402b1ce0(void*);

Unknown_140467b60_This* ABU_UpgradeDetails_DeletingDestructor(Unknown_140467b60_This* aThis, int32 aFlag)
{
    void* ptr = aThis->field_328;
    if (ptr)
        FMemoryFree(ptr);
    Unknown_1402b1ce0(aThis);
    if (aFlag & 1)
        FMemoryFree(aThis);
    return aThis;
}
