// address: 0x140467e30
// name: Unknown_140467e30
// uses: FMemoryFree = 0x1404ec100
// uses: Unknown_1402b1ce0 = 0x1402b1ce0
#include "core.h"

struct Unknown_140467e30_This {
    uint8 unknown_000[0x330];
    void* field_330;   // 0x330: pointer freed by this function
};

extern void FMemoryFree(void*);
extern void Unknown_1402b1ce0(void*);

Unknown_140467e30_This* Unknown_140467e30(Unknown_140467e30_This* aThis, int32 aFlag)
{
    void* ptr = aThis->field_330;
    if (ptr)
        FMemoryFree(ptr);
    Unknown_1402b1ce0(aThis);
    if (aFlag & 1)
        FMemoryFree(aThis);
    return aThis;
}
