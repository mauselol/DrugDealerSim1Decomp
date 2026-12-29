// address: 0x140467770
// name: Unknown_140467770_Type::Unknown_140467770
// attempt: 209 of 211 bytes right, 59 of 60 instructions match
// uses: TArray2CResizeForCopy = 0x14048b6a0
#include "core.h"

// The three 12-byte fields are copied like vectors. Their meanings are unknown.
struct FElem2C
{
    int32 Id;
    FVector A;
    FVector B;
    FVector C;
    bool Flag;
};

void TArray2CResizeForCopy(TArray<FElem2C>* arr, int32 newMax, int32 prevMax);

static inline void CopyElements(FElem2C* dest, const FElem2C* source, uint32 count)
{
    while (count != 0)
    {
        dest->Id = source->Id;
        dest->A = source->A;
        dest->B = source->B;
        dest->C = source->C;
        dest->Flag = source->Flag;
        ++dest;
        ++source;
        --count;
    }
}

struct Unknown_140467770_Type
{
    TArray<FElem2C> Items;
    bool Flag;                                                  // 0x10
    int32 Value;                                                // 0x14

    Unknown_140467770_Type& Unknown_140467770(const Unknown_140467770_Type& other);
};

Unknown_140467770_Type& Unknown_140467770_Type::Unknown_140467770(const Unknown_140467770_Type& other)
{
    if (this != &other)
    {
        int32 prevMax = Items.Max;
        const FElem2C* source = other.Items.Data;
        int32 num = other.Items.Num;
        Items.Num = num;
        if (num == 0 && prevMax == 0)
        {
            Items.Max = num;
        }
        else
        {
            TArray2CResizeForCopy(&Items, num, prevMax);
            FElem2C* dest = Items.Data;
            CopyElements(dest, source, num);
        }
    }
    Flag = other.Flag;
    Value = other.Value;
    return *this;
}
