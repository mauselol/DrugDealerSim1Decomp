// address: 0x140467a50
// name: Unknown_140467a50
// attempt: 249 of 262 bytes right, 61 of 62 instructions match
// uses: FMemoryFree = 0x1404ec100
// uses: Unknown_1402b1ce0 = 0x1402b1ce0
// uses: sub_1404748d0 = 0x1404748d0
// uses: FreeStringIntMap = 0x14029e4d0
#include "core.h"

void FMemoryFree(void* ptr);
void Unknown_1402b1ce0(void* self);
void sub_1404748d0(void* map, int32 slack);
void FreeStringIntMap(void* map, int32 slack);

// A deleting destructor of an unidentified class: two maps, some arrays.
struct Unknown_140467a50_This
{
    uint8 unknown_000[0x330];
    void* field_330;
    uint8 unknown_338[0x8];
    void* field_340;
    uint8 unknown_348[0x18];
    void* field_360;
    uint8 unknown_368[0x18];
    TArray<int32> field_380;
    void* field_390;
    uint8 unknown_398[0x10];
    void* field_3a8;
    uint8 unknown_3b0[0x10];
    void* field_3c0;
    uint8 unknown_3c8[0x18];
    void* field_3e0;
    uint8 unknown_3e8[0x18];
    TArray<void*> field_400;
};

static inline void Release(void* ptr)
{
    if (ptr)
        FMemoryFree(ptr);
}

static inline void Empty(int32*& data, int32& num)
{
    num = 0;
    Release(data);
}

Unknown_140467a50_This* Unknown_140467a50(Unknown_140467a50_This* self, int32 flags)
{
    self->field_400.Num = 0;
    Release(self->field_400.Data);
    sub_1404748d0(&self->field_3c0, 0);
    Release(self->field_3e0);
    Release(self->field_3c0);
    Release(self->field_3a8);
    Release(self->field_390);
    Empty(self->field_380.Data, self->field_380.Num);
    FreeStringIntMap(&self->field_340, 0);
    Release(self->field_360);
    Release(self->field_340);
    Release(self->field_330);
    Unknown_1402b1ce0(self);
    if (flags & 1)
        FMemoryFree(self);
    return self;
}
