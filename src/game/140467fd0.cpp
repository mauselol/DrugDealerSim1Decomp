// address: 0x140467fd0
// name: Unknown_140467fd0
// uses: FMemoryFree = 0x1404ec100
// uses: Unknown_1402b1ce0 = 0x1402b1ce0
#include "core.h"

// A deleting destructor of an unidentified class.
struct Unknown_140467fd0_This
{
    uint8 unknown_000[0x338];
    void* field_338;
    uint8 unknown_340[0x28];
    void* field_368;
    uint8 unknown_370[0x8];
    void* field_378;
    uint8 unknown_380[0x8];
    void* field_388;
    uint8 unknown_390[0x8];
    void* field_398;
    uint8 unknown_3a0[0x8];
    void* field_3a8;
    uint8 unknown_3b0[0x10];
    void* field_3c0;
    uint8 unknown_3c8[0x8];
    void* field_3d0;
    uint8 unknown_3d8[0x8];
    void* field_3e0;
    uint8 unknown_3e8[0x8];
    void* field_3f0;
};

void FMemoryFree(void* ptr);
void Unknown_1402b1ce0(void* self);

Unknown_140467fd0_This* Unknown_140467fd0(Unknown_140467fd0_This* self, int32 flags)
{
    if (self->field_3f0)
        FMemoryFree(self->field_3f0);
    if (self->field_3e0)
        FMemoryFree(self->field_3e0);
    if (self->field_3d0)
        FMemoryFree(self->field_3d0);
    if (self->field_3c0)
        FMemoryFree(self->field_3c0);
    if (self->field_3a8)
        FMemoryFree(self->field_3a8);
    if (self->field_398)
        FMemoryFree(self->field_398);
    if (self->field_388)
        FMemoryFree(self->field_388);
    if (self->field_378)
        FMemoryFree(self->field_378);
    if (self->field_368)
        FMemoryFree(self->field_368);
    if (self->field_338)
        FMemoryFree(self->field_338);
    Unknown_1402b1ce0(self);
    if (flags & 1)
        FMemoryFree(self);
    return self;
}
