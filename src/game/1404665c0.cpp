// address: 0x1404665c0
// name: Unknown_1404665c0
// uses: TArray32ResizeForCopy = 0x14048b2f0
// uses: TArray24ResizeForCopy = 0x14048b260
// uses: FStringResize = 0x140246870
// uses: FMemoryMove = 0x141e3e34a
// uses: FMemoryFree = 0x1404ec100
#include "core.h"

struct FElem24
{
    uint8 Data[0x18];
};

void TArray24ResizeForCopy(TArray<FElem24>* arr, int32 newMax, int32 prevMax);
void FStringResize(TArray<wchar_t>* arr, int32 newNum, int32 oldMax);
void FMemoryMove(void* dest, const void* source, uint64 size);

struct FEntry
{
    FString Text;
    int32 A;
    int32 B;
};

struct Unknown_1404635b0_Type
{
    int64 Id;
    TArray<FEntry> Items;
    int32 Value;                                                // 0x18

};

static inline void CopyString(FString* dest, const FString& source)
{
    dest->Text.Data = 0;
    int32 length = source.Text.Num;
    const wchar_t* chars = source.Text.Data;
    dest->Text.Num = length;
    if (length == 0)
    {
        dest->Text.Max = 0;
    }
    else
    {
        FStringResize(&dest->Text, length, 0);
        FMemoryMove(dest->Text.Data, chars, (uint64)length * 2);
    }
}

static inline void CopyEntries(FEntry* dest, const FEntry* source, int32 count)
{
    while (count != 0)
    {
        CopyString(&dest->Text, source->Text);
        dest->A = source->A;
        dest->B = source->B;
        ++dest;
        ++source;
        --count;
    }
}

static inline void CopyArray(TArray<FEntry>& target, const TArray<FEntry>& from)
{
    target.Data = 0;
    int32 num = from.Num;
    const FEntry* source = from.Data;
    target.Num = num;
    if (num == 0)
    {
        target.Max = 0;
    }
    else
    {
        TArray24ResizeForCopy((TArray<FElem24>*)&target, num, 0);
        FEntry* dest = target.Data;
        CopyEntries(dest, source, num);
    }
}


struct FElem32
{
    uint8 Data[0x20];
};

void TArray32ResizeForCopy(TArray<FElem32>* arr, int32 newMax, int32 prevMax);
void FMemoryFree(void* ptr);

static inline void DestroyStrings(FEntry* entry, int32 count)
{
    while (count != 0)
    {
        if (entry->Text.Text.Data)
            FMemoryFree(entry->Text.Text.Data);
        ++entry;
        --count;
    }
}

static inline void DestroyItems(TArray<FEntry>& items)
{
    DestroyStrings(items.Data, items.Num);
    if (items.Data)
        FMemoryFree(items.Data);
}

static inline void DestroyElements(Unknown_1404635b0_Type* element, int32 count)
{
    while (count != 0)
    {
        DestroyItems(element->Items);
        ++element;
        --count;
    }
}

static inline void CopyElements(Unknown_1404635b0_Type* dest, const Unknown_1404635b0_Type* source, int32 count)
{
    while (count != 0)
    {
        dest->Id = source->Id;
        CopyArray(dest->Items, source->Items);
        dest->Value = source->Value;
        ++dest;
        ++source;
        --count;
    }
}

TArray<Unknown_1404635b0_Type>* Unknown_1404665c0(TArray<Unknown_1404635b0_Type>* target,
                                                  const TArray<Unknown_1404635b0_Type>* from)
{
    if (target != from)
    {
        DestroyElements(target->Data, target->Num);
        int32 num = from->Num;
        const Unknown_1404635b0_Type* source = from->Data;
        int32 max = target->Max;
        target->Num = num;
        if (num == 0 && max == 0)
        {
            target->Max = 0;
        }
        else
        {
            TArray32ResizeForCopy((TArray<FElem32>*)target, num, max);
            CopyElements(target->Data, source, num);
        }
    }
    return target;
}
