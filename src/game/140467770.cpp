// address: 0x140467770
// name: Unknown_140467770_Type::Unknown_140467770
// uses: TArray2CResizeForCopy = 0x14048b6a0
#include "core.h"

struct FElem2C
{
    int32 Id;
    FVector A;
    FVector B;
    FVector C;
    bool Flag;
};

void TArray2CResizeForCopy(TArray<FElem2C>* arr, int32 newMax, int32 prevMax);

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
            const FElem2C* from = source;
            int32 count = num;
            while (count != 0)
            {
                dest->Id = from->Id;
                dest->A = from->A;
                dest->B = from->B;
                dest->C = from->C;
                dest->Flag = from->Flag;
                // NOTE: the game reads A.Z here and drops it. The read is
                // removed, but its local keeps the source pointer in rcx.
                float aZ = from->A.Z;
                (void)aZ;
                ++dest;
                ++from;
                --count;
            }
        }
    }
    Flag = other.Flag;
    Value = other.Value;
    return *this;
}
