// address: 0x14047bb90
// name: USDB_BodyHealth_InitBucketAsFactors
#include "core.h"

// Only the parts written here are known: each object holds floats at 0x100.
struct FBlock
{
    uint8 unknown_000[0x100];
    float values[0x15];
};

struct Unknown_14047bb90_Owner
{
    uint8 unknown_000[0x28];
    FBlock* first;                                              // 0x28
    FBlock* second;                                             // 0x30
    FBlock* third;                                              // 0x38
    FBlock* fourth;                                             // 0x40
    FBlock* fifth;                                              // 0x48
};

static inline void Zero(float* values, int32 from, int32 to)
{
    for (int32 i = from; i < to; ++i)
        values[i] = 0.0f;
}

void USDB_BodyHealth_InitBucketAsFactors(Unknown_14047bb90_Owner* self)
{
    Zero(self->first->values, 0, 8);
    Zero(self->second->values, 0, 6);
    FBlock* third = self->third;
    Zero(third->values, 0, 8);
    third->values[8] = 1.0f;
    third->values[9] = 1.0f;
    Zero(third->values, 10, 0x15);
    Zero(self->fourth->values, 0, 4);
    float* fifth = self->fifth->values;
    fifth[0] = 1.0f;
    fifth[1] = 1.0f;
    Zero(fifth, 2, 5);
}
