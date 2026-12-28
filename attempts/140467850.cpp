// address: 0x140467850
// name: Unknown_140467850
// attempt: 112 of 398 bytes right, 77 of 123 instructions match
// Copy assignment of a struct of four lists, each with a flag and a number behind it.
// uses: sub_140467770 = 0x140467770
// uses: TArray80ResizeForCopy = 0x14048b610
// uses: TArray20ResizeForCopy = 0x14048b580
#include "core.h"

struct FElem80
{
    int32 Id;
    uint8 unknown_04[0xc];
    int32 Values[12];
    uint8 Flag;
    uint8 unknown_41[0xf];
};

struct FElem20
{
    int32 Id;
    int32 Values[3];
    uint8 Flag;
    uint8 unknown_11[0x3];
};

void TArray80ResizeForCopy(TArray<FElem80>* arr, int32 newMax, int32 prevMax);
void TArray20ResizeForCopy(TArray<FElem20>* arr, int32 newMax, int32 prevMax);

struct FList2C
{
    uint8 unknown_00[0x18];
};

struct FList80
{
    TArray<FElem80> Items;
    uint8 Flag;
    int32 Value;
};

struct FList20
{
    TArray<FElem20> Items;
    uint8 Flag;
    int32 Value;
};

struct FLists
{
    FList2C First;
    FList80 Second;
    FList2C Third;
    FList20 Fourth;
};

void sub_140467770(FList2C* to, const FList2C* from);

static inline void CopyElement(FElem80& to, const FElem80& from)
{
    to.Id = from.Id;
    to.Values[0] = from.Values[0];
    to.Values[1] = from.Values[1];
    to.Values[2] = from.Values[2];
    to.Values[3] = from.Values[3];
    to.Values[4] = from.Values[4];
    to.Values[5] = from.Values[5];
    to.Values[6] = from.Values[6];
    to.Values[7] = from.Values[7];
    to.Values[8] = from.Values[8];
    to.Values[9] = from.Values[9];
    to.Values[10] = from.Values[10];
    auto valuesValue = from.Values[11];
    to.Values[11] = valuesValue;
    to.Flag = from.Flag;
}

static inline void CopyElement(FElem20& to, const FElem20& from)
{
    to.Values[0] = from.Values[0];
    to.Flag = from.Flag;

    to.Id = from.Id;
    to.Values[0] = from.Values[0];
    to.Values[1] = from.Values[1];
    to.Values[2] = from.Values[2];

}

template <class T>
static inline void CopyToEmpty(TArray<T>& to, const T* source, int32 num, int32 prevMax,
void (*resize)(TArray<T>*, int32, int32))
{
    to.Num = num;
    if (!(num == 0 && prevMax == 0))
    {
        resize(&to, num, prevMax);
        T* dest = to.Data;
        for (int32 count = num; count != 0; --count)
            CopyElement(*dest++, *source++);
    }
    else
    {
        to.Max = num;
    }
}
static inline void CopyList(FList80& to, const FList80& from)
{
    if (&to.Items != &from.Items)
        CopyToEmpty(to.Items, from.Items.Data, from.Items.Num, to.Items.Max, TArray80ResizeForCopy);
    to.Flag = from.Flag;
    to.Value = from.Value;
}

static inline void CopyList(FList20& to, const FList20& from)
{
    if (&to.Items != &from.Items)
        CopyToEmpty(to.Items, from.Items.Data, from.Items.Num, to.Items.Max, TArray20ResizeForCopy);
    to.Flag = from.Flag;
    to.Value = from.Value;
}

FLists& Unknown_140467850(FLists& to, const FLists& from)
{
    sub_140467770(&to.First, &from.First);
    CopyList(to.Second, from.Second);
    sub_140467770(&to.Third, &from.Third);
    CopyList(to.Fourth, from.Fourth);
    return to;
}
