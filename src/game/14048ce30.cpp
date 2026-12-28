// address: 0x14048ce30
// name: Unknown_14048ce30
// uses: FMemoryFree = 0x1404ec100
#include "core.h"

void FMemoryFree(void* ptr);

struct Unknown_14048ce30_Owner
{
    uint8 unknown_0[0xf4];
    int32 count;                                                // 0xf4
    uint8 unknown_f8[0x8];
    int32 values[10];                                           // 0x100
};

// Frees the array, so the game probably took it by value; a reference gives the same bytes.
void Unknown_14048ce30(Unknown_14048ce30_Owner* self, TArray<int32>& data, int32 offset)
{
    if (data.Num >= self->count + offset)
    {
        for (int32 i = 0; i < 10; i++)
            self->values[i] = data.Data[offset + i];
    }
    if (data.Data)
        FMemoryFree(data.Data);
}
