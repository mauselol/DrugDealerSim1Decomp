// address: 0x14047bc60
// name: Unknown_14047bc60
#include "core.h"

struct Unknown_Block
{
    uint8 unknown_000[0x100];
    float values[0x15];
};

struct Unknown_14047bc60Owner
{
    uint8 unknown_000[0xf0];
    Unknown_Block* first;
    Unknown_Block* second;
    Unknown_Block* third;
    Unknown_Block* fourth;
    Unknown_Block* fifth;
};

void Unknown_14047bc60(Unknown_14047bc60Owner* self)
{
    Unknown_Block* v = self->first;
    v->values[0] = 0.0f; v->values[1] = 0.0f; v->values[2] = 0.0f; v->values[3] = 0.0f;
    v->values[4] = 0.0f; v->values[5] = 0.0f; v->values[6] = 0.0f; v->values[7] = 0.0f;
    v = self->second;
    v->values[0] = 0.0f; v->values[1] = 0.0f; v->values[2] = 0.0f; v->values[3] = 0.0f;
    v->values[4] = 0.0f; v->values[5] = 0.0f;
    v = self->third;
    v->values[0] = 0.0f; v->values[1] = 0.0f; v->values[2] = 0.0f; v->values[3] = 0.0f;
    v->values[4] = 0.0f; v->values[5] = 0.0f; v->values[6] = 0.0f; v->values[7] = 0.0f;
    v->values[8] = 1.0f; v->values[9] = 1.0f; v->values[10] = 0.0f;
    v->values[11] = 0.0f; v->values[12] = 0.0f; v->values[13] = 0.0f; v->values[14] = 0.0f; v->values[15] = 0.0f;
    v->values[16] = 0.0f; v->values[17] = 0.0f; v->values[18] = 0.0f; v->values[19] = 0.0f; v->values[20] = 0.0f;
    v = self->fourth;
    v->values[0] = 0.0f; v->values[1] = 0.0f; v->values[2] = 0.0f; v->values[3] = 0.0f;
    v = self->fifth;
    v->values[0] = 1.0f; v->values[1] = 1.0f; v->values[2] = 0.0f;
    v->values[3] = 0.0f; v->values[4] = 0.0f;
}
