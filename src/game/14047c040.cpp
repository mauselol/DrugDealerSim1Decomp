// address: 0x14047c040
// name: USDB_BodyHealthComp_InitBucketAsMinClamp
#include "core.h"

struct Unknown_14047c040_Params
{
    uint8 unknown_000[0x100];
    float values[21];                                           // 0x100
};

struct Unknown_14047c040Class
{
    uint8 unknown_00[0xf0];
    Unknown_14047c040_Params* first;                            // 0xf0
    Unknown_14047c040_Params* second;                           // 0xf8
    Unknown_14047c040_Params* third;                            // 0x100
    Unknown_14047c040_Params* fourth;                           // 0x108
    Unknown_14047c040_Params* fifth;                            // 0x110
};

static inline void Zero(float* values, int32 from, int32 to)
{
    for (int32 i = from; i < to; i++)
        values[i] = 0.0f;
}

void USDB_BodyHealthComp_InitBucketAsMinClamp(Unknown_14047c040Class* self)
{
    Zero(self->first->values, 0, 8);
    Zero(self->second->values, 0, 6);
    Zero(self->third->values, 0, 8);
    self->third->values[8] = 0.5f;
    self->third->values[9] = 0.65f;
    Zero(self->third->values, 10, 21);
    self->fourth->values[0] = 0.2f;
    Zero(self->fourth->values, 1, 4);
    self->fifth->values[0] = 0.7f;
    self->fifth->values[1] = 0.45f;
    Zero(self->fifth->values, 2, 5);
}
