// address: 0x14045f8f0
// name: ALockpickPuzzle_Constructor
// attempt: 107 of 2255 bytes right, 374 of 517 instructions match
// uses: TArrayFloatResizeGrow = 0x1402468e0
// uses: Unknown_141174200 = 0x141174200
// uses: VTable_141fa7498 = 0x141fa7498
#include "core.h"

void* Unknown_141174200(void* self);
extern uint64 VTable_141fa7498;
void TArrayFloatResizeGrow(void* arr, int32 prevNum);

struct FActorLayout
{
    void* vtable;
    uint8 pad_008[0x2c];
    uint8 tickFlags;
    uint8 pad_035[0x2f3];
    uint64 f328;
    int32 f330;
    float f334;
    float f338;
    uint16 f33c;
    float f340;
    uint32 f344;
    uint32 f348;
    uint32 f34c;
    uint32 f350;
    int32 f354;
    float f358;
    int32 f35c;
    uint64 f360;
    int32 f368;
    uint32 pad_36c;
    TArray<float> a370;
    TArray<float> a380;
    TArray<float> a390;
    TArray<float> a3a0;
    TArray<float> a3b0;
    TArray<float> a3c0;
    TArray<float> a3d0;
    TArray<float> a3e0;
    TArray<float> a3f0;
    TArray<float> a400;
    TArray<float> a410;
    TArray<float> a420;
    uint64 f430;
    uint64 f438;
    uint16 f440;
    uint8 f442;
    uint8 pad_443;
    uint32 f444;
    uint32 f448;
    uint32 f44c;
    uint32 f450;
    int32 f454;
    uint8 f458;
    uint8 pad_459[3];
    int32 f45c;
    float f460;
    float f464;
    float f468;
    int32 f46c;
    uint64 f470;
    float f478;
    uint8 f47c;
    uint8 pad_47d[3];
    uint64 f480;
    uint64 f488;
    int32 f490;
};

static __forceinline void InitFloatArray(TArray<float>& arr)
{
    arr.Data = nullptr;
    arr.Num = 0;
    arr.Max = 0;
}

static __forceinline void AddFloat(TArray<float>& arr, float value)
{
    int32 index = arr.Num;
    arr.Num = index + 1;
    if (arr.Num > arr.Max)
        TArrayFloatResizeGrow(&arr, index);
    arr.Data[index] = value;
}

void* ALockpickPuzzle_Constructor(FActorLayout* a)
{
    a = (FActorLayout*)Unknown_141174200(a);
    a->tickFlags |= 2;
    a->vtable = (void*)&VTable_141fa7498;

    a->f328 = 0;
    a->f330 = 0;
    a->f334 = 90.0f;
    a->f338 = 0.75f;
    a->f33c = 0;
    a->f340 = -1.0f;
    a->f344 = 0;
    a->f348 = 0;
    a->f34c = 0;
    a->f350 = 0;
    a->f354 = 0;
    a->f358 = 100.0f;
    a->f35c = 0;
    a->f360 = 0;
    a->f368 = 0;

    InitFloatArray(a->a380);
    InitFloatArray(a->a390);
    InitFloatArray(a->a3a0);

    a->f430 = 0;
    a->f438 = 0;
    a->f440 = 0;
    a->f442 = 0;
    a->f444 = 0;
    a->f448 = 0;
    a->f44c = 0;
    a->f450 = 0;
    a->f454 = 0;
    a->f458 = 0;
    a->f45c = 6;
    a->f460 = 30.0f;
    a->f464 = 2.5f;
    a->f468 = 0.3f;
    a->f46c = 0;
    a->f470 = 0;
    a->f478 = -1.0f;
    a->f47c = 0;
    a->f480 = 0;
    a->f488 = 0;
    a->f490 = 0;

    InitFloatArray(a->a370);
    InitFloatArray(a->a3b0);
    InitFloatArray(a->a3c0);
    InitFloatArray(a->a3d0);
    InitFloatArray(a->a3e0);
    InitFloatArray(a->a3f0);
    InitFloatArray(a->a400);
    InitFloatArray(a->a410);
    InitFloatArray(a->a420);

    AddFloat(a->a370, 30.0f);
    AddFloat(a->a380, 150.0f);
    AddFloat(a->a370, 30.0f);
    AddFloat(a->a380, 150.0f);
    AddFloat(a->a370, 30.0f);
    AddFloat(a->a380, 150.0f);

    AddFloat(a->a390, 30.0f);
    AddFloat(a->a3a0, 90.0f);
    AddFloat(a->a390, 45.0f);
    AddFloat(a->a3a0, 135.0f);
    AddFloat(a->a390, 45.0f);
    AddFloat(a->a3a0, 180.0f);

    AddFloat(a->a3b0, 3.5f);
    AddFloat(a->a3b0, 1.6f);
    AddFloat(a->a3b0, 0.8f);

    AddFloat(a->a3c0, 40.0f);
    AddFloat(a->a3c0, 30.0f);
    AddFloat(a->a3c0, 20.0f);

    AddFloat(a->a3d0, 40.0f);
    AddFloat(a->a3d0, 30.0f);
    AddFloat(a->a3d0, 20.0f);

    AddFloat(a->a3e0, 0.5f);
    AddFloat(a->a3e0, 0.35f);
    AddFloat(a->a3e0, 0.2f);

    AddFloat(a->a3f0, 0.3f);
    AddFloat(a->a3f0, 0.2f);
    AddFloat(a->a3f0, 0.1f);

    AddFloat(a->a400, 0.15f);
    AddFloat(a->a400, 0.1f);
    AddFloat(a->a400, 0.05f);

    AddFloat(a->a410, 2.0f);
    AddFloat(a->a410, 2.0f);
    AddFloat(a->a410, 2.0f);

    AddFloat(a->a420, 12.0f);
    AddFloat(a->a420, 15.0f);
    AddFloat(a->a420, 18.0f);

    return a;
}
