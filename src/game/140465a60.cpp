// address: 0x140465a60
// name: Unknown_140465a60
// uses: FMemoryFree = 0x1404ec100
// uses: Unknown_1404658f0 = 0x1404658f0
// uses: Unknown_140251650 = 0x140251650
// uses: Unknown_14027ef60 = 0x14027ef60
#include "core.h"

void FMemoryFree(void* ptr);
struct FElem38;
void Unknown_1404658f0(TArray<FElem38>* arr);
void Unknown_140251650(void* ptr);
void Unknown_14027ef60(void* arr, int32 value);

void Unknown_140465a60(void* self)
{
    uint8* p = (uint8*)self;
    int32 count = *(int32*)(p + 8);
    uint8** data = *(uint8***)p;
    if (count)
    {
        do
        {
            uint8* e = *data;
            if (*(void**)(e + 0x280)) FMemoryFree(*(void**)(e + 0x280));
            if (*(void**)(e + 0x260)) FMemoryFree(*(void**)(e + 0x260));
            if (*(void**)(e + 0x248)) FMemoryFree(*(void**)(e + 0x248));
            if (*(void**)(e + 0x228)) FMemoryFree(*(void**)(e + 0x228));
            if (*(void**)(e + 0x218)) FMemoryFree(*(void**)(e + 0x218));
            if (*(void**)(e + 0x200)) FMemoryFree(*(void**)(e + 0x200));
            if (*(void**)(e + 0x1f0)) FMemoryFree(*(void**)(e + 0x1f0));
            if (*(void**)(e + 0x1e0)) FMemoryFree(*(void**)(e + 0x1e0));
            Unknown_1404658f0((TArray<FElem38>*)(e + 0x1d0));
            Unknown_140251650(e + 0x158);
            Unknown_140251650(e + 0xe8);
            if (*(void**)(e + 0xd0)) FMemoryFree(*(void**)(e + 0xd0));
            Unknown_140251650(e + 0x10);
            FMemoryFree(*data);
            ++data;
            --count;
        } while (count);
    }
    *(int32*)(p + 8) = 0;
    if (*(int32*)(p + 0xc))
        Unknown_14027ef60(p, 0);
    if (*(void**)p) FMemoryFree(*(void**)p);
}
