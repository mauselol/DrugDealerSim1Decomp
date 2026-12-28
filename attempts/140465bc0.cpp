// address: 0x140465bc0
// name: Unknown_140465bc0::Unknown_140465bc0_Release
// attempt: 62 of 70 bytes right, 21 of 22 instructions match
// uses: FMemoryFree = 0x1404ec100
// uses: Unknown_141766e40 = 0x141766e40
#include "core.h"

struct FDelegateHandle { uint64 ID; };

void FMemoryFree(void* memory);
void Unknown_141766e40(void* object, FDelegateHandle value);

struct Unknown_140465bc0 {
    void* object;                       // 0x00
    void* first;                        // 0x08
    uint8 unknown_10[0x20];
    void* second;                       // 0x30
    uint8 unknown_38[0x10];
    FDelegateHandle value;                      // 0x48
    bool active;                        // 0x50
    void Unknown_140465bc0_Release();
};

static inline void Remove(Unknown_140465bc0* self)
{
    Unknown_141766e40(self->object, self->value);
}

void Unknown_140465bc0::Unknown_140465bc0_Release()
{
    if (active) {
        active = false;
        Remove(this);
        if (second)
            FMemoryFree(second);
        if (first)
            FMemoryFree(first);
    }
}
