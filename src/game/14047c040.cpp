// address: 0x14047c040
// name: Unknown_14047c040Class::Unknown_14047c040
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

    void Unknown_14047c040();
};

static inline void Zero(float* values, int32 from, int32 to)
{
    for (int32 i = from; i < to; i++)
        values[i] = 0.0f;
}

void Unknown_14047c040Class::Unknown_14047c040()
{
    Zero(first->values, 0, 8);
    Zero(second->values, 0, 6);
    Zero(third->values, 0, 8);
    third->values[8] = 0.5f;
    third->values[9] = 0.65f;
    Zero(third->values, 10, 21);
    fourth->values[0] = 0.2f;
    Zero(fourth->values, 1, 4);
    fifth->values[0] = 0.7f;
    fifth->values[1] = 0.45f;
    Zero(fifth->values, 2, 5);
}
