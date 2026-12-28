// address: 0x1404635b0
// name: Unknown_1404635b0_Type::Unknown_1404635b0
// uses: TArray24ResizeForCopy = 0x14048b260
// uses: FStringResize = 0x140246870
// uses: FMemoryMove = 0x141e3e34a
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

    Unknown_1404635b0_Type* Unknown_1404635b0(const Unknown_1404635b0_Type& other);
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

Unknown_1404635b0_Type* Unknown_1404635b0_Type::Unknown_1404635b0(const Unknown_1404635b0_Type& other)
{
    Id = other.Id;
    CopyArray(Items, other.Items);
    Value = other.Value;
    return this;
}
