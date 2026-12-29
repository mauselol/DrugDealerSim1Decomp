// address: 0x140468230
// name: UDayConditionsLoggerComponent_DeletingDestructor
// uses: FMemoryFree = 0x1404ec100
// uses: Unknown_1402b2930 = 0x1402b2930
// Several classes share this vtable entry.
#include "core.h"

struct Unknown_140468230_This {
    uint8 unknown_000[0xf0];
    void* field_f0;
};

extern void FMemoryFree(void*);
extern void Unknown_1402b2930(void*);

Unknown_140468230_This* UDayConditionsLoggerComponent_DeletingDestructor(Unknown_140468230_This* aThis, int32 aFlag)
{
    void* ptr = aThis->field_f0;
    if (ptr)
        FMemoryFree(ptr);
    Unknown_1402b2930(aThis);
    if (aFlag & 1)
        FMemoryFree(aThis);
    return aThis;
}
