// address: 0x1404681b0
// name: Unknown_1404681b0
// uses: FMemoryFree = 0x1404ec100
// uses: Unknown_1402b2930 = 0x1402b2930
#include "core.h"

// No callers are known and no class owns an identified pointer field at offset 0xf8,
// so the class this belongs to cannot be identified. It reads a pointer at this+0xf8,
// frees it, runs Unknown_1402b2930(this), then conditionally frees this itself.
struct Unknown_1404681b0_This {
    uint8 unknown_000[0xf8];
    void* field_f8;   // 0xf8: pointer freed by this function
};

extern void FMemoryFree(void*);
extern void Unknown_1402b2930(void*);

Unknown_1404681b0_This* Unknown_1404681b0(Unknown_1404681b0_This* aThis, int32 aFlag)
{
    void* ptr = aThis->field_f8;
    if (ptr)
        FMemoryFree(ptr);
    Unknown_1402b2930(aThis);
    if (aFlag & 1)
        FMemoryFree(aThis);
    return aThis;
}
