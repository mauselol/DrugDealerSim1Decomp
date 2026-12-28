// address: 0x1404932a0
// name: Unknown_1404932a0
// uses: Unknown_141296020 = 0x141296020
// uses: sub_14046c3b0 = 0x14046c3b0
#include "core.h"

void Unknown_141296020(void* self);
void sub_14046c3b0(void* self, float value);

void Unknown_1404932a0(void* self, float amount)
{
    uint8* p = (uint8*)self;
    Unknown_141296020(self);
    float value = amount + *(float*)(p + 0x230);
    *(int32*)(p + 0x22c) += 1;
    *(float*)(p + 0x230) = value;
    if (value > 0.5f)
    {
        sub_14046c3b0(self, value);
        *(int32*)(p + 0x230) = 0;
    }
}
