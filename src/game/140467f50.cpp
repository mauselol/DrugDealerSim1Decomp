// address: 0x140467f50
// name: Unknown_140467f50
// uses: FMemoryFree = 0x1404ec100
// uses: Unknown_1402b1ce0 = 0x1402b1ce0
#include "core.h"

// Deleting destructor; no callers are known, so the class is not identified.
struct Unknown_140467f50_This
{
    uint8 unknown_000[0x5240];
    void* field_5240;
    uint8 unknown_5248[0x10];
    void* field_5258;
    uint8 unknown_5260[0x10];
    void* field_5270;
    uint8 unknown_5278[0x10];
    void* field_5288;
};

void FMemoryFree(void* ptr);
void Unknown_1402b1ce0(void* self);

Unknown_140467f50_This* Unknown_140467f50(Unknown_140467f50_This* self, int32 flags)
{
    if (self->field_5288)
        FMemoryFree(self->field_5288);
    if (self->field_5270)
        FMemoryFree(self->field_5270);
    if (self->field_5258)
        FMemoryFree(self->field_5258);
    if (self->field_5240)
        FMemoryFree(self->field_5240);
    Unknown_1402b1ce0(self);
    if (flags & 1)
        FMemoryFree(self);
    return self;
}
