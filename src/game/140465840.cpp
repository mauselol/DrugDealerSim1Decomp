// address: 0x140465840
// name: sub_140465840
// uses: DestroyEffectSetElements = 0x140465c80
// uses: FMemoryFree = 0x1404ec100
#include "core.h"

void DestroyEffectSetElements(void* elements);
void FMemoryFree(void* ptr);

struct FEffectList
{
    uint8* Data;
    int32 Num;
    int32 Max;
};

struct FEffectPart
{
    uint8 Set[0x40];
    FEffectList List;
};

struct FEntry
{
    FEffectPart First;
    FEffectPart Second;
};

static inline void FreeData(uint8* const& data)
{
    if (data)
        FMemoryFree(data);
}

static inline void DestroyList(FEffectList& list)
{
    list.Num = 0;
    FreeData(list.Data);
}

static inline void DestroyPart(FEffectPart& part)
{
    DestroyList(part.List);
    DestroyEffectSetElements(part.Set);
}

static inline void DestroyEntry(FEntry& entry)
{
    DestroyPart(entry.Second);
    DestroyPart(entry.First);
}

static inline void DestroyEntries(FEntry* entry, int32 count)
{
    while (count != 0)
    {
        DestroyEntry(*entry);
        ++entry;
        --count;
    }
}

void sub_140465840(TArray<FEntry>* arr)
{
    DestroyEntries(arr->Data, arr->Num);
    if (arr->Data)
        FMemoryFree(arr->Data);
}
