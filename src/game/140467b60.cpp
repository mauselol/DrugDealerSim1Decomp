// address: 0x140467b60
// name: Unknown_140467b60
// uses: FMemoryFree = 0x1404ec100
// uses: Unknown_1402b1ce0 = 0x1402b1ce0
#include "core.h"

// No callers are known and several classes have a pointer field at offset 0x328, so
// the class this belongs to cannot be identified. It reads a pointer at this+0x328,
// frees it, runs Unknown_1402b1ce0(this), then conditionally frees this itself.
struct Unknown_140467b60_This {
    uint8 unknown_000[0x328];
    void* field_328;   // 0x328: pointer freed by this function
};

extern void FMemoryFree(void*);
extern void Unknown_1402b1ce0(void*);

Unknown_140467b60_This* Unknown_140467b60(Unknown_140467b60_This* aThis, int32 aFlag)
{
    void* ptr = aThis->field_328;
    if (ptr)
        FMemoryFree(ptr);
    Unknown_1402b1ce0(aThis);
    if (aFlag & 1)
        FMemoryFree(aThis);
    return aThis;
}
