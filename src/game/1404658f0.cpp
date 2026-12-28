// address: 0x1404658f0
// name: Unknown_1404658f0
// uses: FMemoryFree = 0x1404ec100
#include "core.h"

void FMemoryFree(void* ptr);

struct FOwned
{
    void* Data;
    int32 Num;
    int32 Max;
    ~FOwned() { if (Data) FMemoryFree(Data); }
};

struct FElem38
{
    uint8 unknown_0[0x8];
    FOwned a;                                                   // 0x08
    FOwned b;                                                   // 0x18
    FOwned c;                                                   // 0x28
};

void Unknown_1404658f0(TArray<FElem38>* arr)
{
    FElem38* e = arr->Data;
    for (int32 n = arr->Num; n != 0; --n, ++e)
    {
        if (e->c.Data) FMemoryFree(e->c.Data);
        if (e->b.Data) FMemoryFree(e->b.Data);
        if (e->a.Data) FMemoryFree(e->a.Data);
    }
    if (arr->Data) FMemoryFree(arr->Data);
}
