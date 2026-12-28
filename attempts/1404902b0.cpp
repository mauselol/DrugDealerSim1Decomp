// address: 0x1404902b0
// name: Unknown_1404902b0
// attempt: 44 of 632 bytes right, 36 of 152 instructions match
// Appends a count and then that many grid values to the save array, continuing in a second grid at the end of the first.
#include "core.h"

struct Unknown_Grid
{
    uint8 unknown_000[0x28];
    int32 width;
    int32 height;
    uint8 unknown_030[0x10];
    float* values;
};

struct Unknown_SaveTarget
{
    uint8 unknown_000[0xf0];
    TArray<float> saveSpace;
};

struct Unknown_SaveOwner
{
    uint8 unknown_000[0x3b0];
    Unknown_SaveTarget* target;
};

struct Unknown_GridComponent
{
    uint8 unknown_000[0x120];
    Unknown_SaveOwner* owner;
    uint8 unknown_128[0x284];
    int32 maxValues;
    int32 maxRows;
};

static inline int32 Min(int32 a, int32 b)
{
    return a <= b ? a : b;
}

void Unknown_1404902b0(Unknown_GridComponent* self, Unknown_Grid* grid, Unknown_Grid* next, int32 outIndex, int32 start)
{
    int32 count = Min(Min(grid->height * self->maxRows, self->maxValues), grid->height * grid->width);
    self->owner->target->saveSpace.Data[outIndex - 1] = (float)count;
    int32 position = start;
    int32 cell = start;
    for (int32 i = 0; i < count; ++i)
    {
        self->owner->target->saveSpace.Data[outIndex + i] = grid->values[position];
        if (cell + 1 < grid->height * grid->width)
        {
            ++cell;
            ++position;
        }
        else
        {
            cell = 0;
            position = 0;
            grid = next;
        }
    }
}
