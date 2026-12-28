// address: 0x14048d160
// name: Unknown_14048d160_Owner::Unknown_14048d160
// uses: FMemoryFree = 0x1404ec100
#include "core.h"

void FMemoryFree(void* ptr);

struct Unknown_14048d160_Owner
{
    uint8 unknown_0[0xf4];
    int32 count;                                                // 0xf4
    uint8 unknown_f8[0x8];
    int32 values[5];                                            // 0x100

    void Unknown_14048d160(TArray<int32>* data, int32 index);
};

void Unknown_14048d160_Owner::Unknown_14048d160(TArray<int32>* data, int32 index)
{
    if (data->Num >= index + count)
    {
        values[0] = data->Data[index];
        values[1] = data->Data[index + 1];
        values[2] = data->Data[index + 2];
        values[3] = data->Data[index + 3];
        values[4] = data->Data[index + 4];
    }
    // The game takes the array by value and frees it here.
    if (data->Data) FMemoryFree(data->Data);
}
