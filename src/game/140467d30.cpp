// address: 0x140467d30
// name: Unknown_140467d30
// uses: FMemoryFree = 0x1404ec100
// uses: Unknown_1402b1ce0 = 0x1402b1ce0
#include "core.h"

// A deleting destructor of an unidentified class: frees 12 buffers, runs the base destructor, then frees itself.
struct Unknown_140467d30_This {
    uint8 unknown_000[0x370];
    void* field_370;
    uint8 unknown_378[0x8];
    void* field_380;
    uint8 unknown_388[0x8];
    void* field_390;
    uint8 unknown_398[0x8];
    void* field_3a0;
    uint8 unknown_3a8[0x8];
    void* field_3b0;
    uint8 unknown_3b8[0x8];
    void* field_3c0;
    uint8 unknown_3c8[0x8];
    void* field_3d0;
    uint8 unknown_3d8[0x8];
    void* field_3e0;
    uint8 unknown_3e8[0x8];
    void* field_3f0;
    uint8 unknown_3f8[0x8];
    void* field_400;
    uint8 unknown_408[0x8];
    void* field_410;
    uint8 unknown_418[0x8];
    void* field_420;
};

void FMemoryFree(void* ptr);
void Unknown_1402b1ce0(void* ptr);

Unknown_140467d30_This* Unknown_140467d30(Unknown_140467d30_This* self, int32 flags)
{
    if (self->field_420)
        FMemoryFree(self->field_420);
    if (self->field_410)
        FMemoryFree(self->field_410);
    if (self->field_400)
        FMemoryFree(self->field_400);
    if (self->field_3f0)
        FMemoryFree(self->field_3f0);
    if (self->field_3e0)
        FMemoryFree(self->field_3e0);
    if (self->field_3d0)
        FMemoryFree(self->field_3d0);
    if (self->field_3c0)
        FMemoryFree(self->field_3c0);
    if (self->field_3b0)
        FMemoryFree(self->field_3b0);
    if (self->field_3a0)
        FMemoryFree(self->field_3a0);
    if (self->field_390)
        FMemoryFree(self->field_390);
    if (self->field_380)
        FMemoryFree(self->field_380);
    if (self->field_370)
        FMemoryFree(self->field_370);
    Unknown_1402b1ce0(self);
    if (flags & 1)
        FMemoryFree(self);
    return self;
}
