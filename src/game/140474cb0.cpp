// address: 0x140474cb0
// name: Unknown_140474cb0Class::Unknown_140474cb0
// uses: Unknown_1402ff420 = 0x1402ff420
// uses: TArrayFloatResizeGrow = 0x1402468e0
// uses: Unknown_14027e480 = 0x14027e480
// uses: Unknown_14073e8e0 = 0x14073e8e0
#include "core.h"

struct Unknown_140474cb0Item
{
    uint8 unknown_00[0x80];
    uint8 flags;
};

void Unknown_1402ff420(void* arr, int32 prevNum);
void TArrayFloatResizeGrow(void* arr, int32 prevNum);
void Unknown_14027e480(void* arr, int32 prevNum);
bool Unknown_14073e8e0(Unknown_140474cb0Item* item, bool flag);

struct Unknown_140474cb0Class
{
    TArray<Unknown_140474cb0Item*> items;
    TArray<int32> values;
    int32 count;
    uint8 unknown_24[0x44];
    TArray<bool> flagged;
    TArray<bool> results;
    uint8 unknown_88[0x10];
    float firstMin;
    float firstMax;
    float secondMin;
    float secondMax;
    uint8 unknown_a8[0x4];
    bool firstNoMin;
    bool firstNoMax;
    bool secondNoMin;
    bool secondNoMax;

    bool Unknown_140474cb0(Unknown_140474cb0Item* item, const float* point, int32 value);
};

template <class T> static __forceinline void ArrayAdd(TArray<T>& list, const T& element, void (*grow)(void*, int32))
{
    int32 index = list.Num++;
    if (list.Num > list.Max)
        grow(&list, index);
    list.Data[index] = element;
}

static __forceinline bool InLimits(const float& value, const float& low, const float& high, const bool& noLow, const bool& noHigh)
{
    if (noLow == true && value <= high)
        return true;
    if (noHigh == true && value > low)
        return true;
    return value > low && value <= high;
}

bool Unknown_140474cb0Class::Unknown_140474cb0(Unknown_140474cb0Item* item, const float* point, int32 value)
{
    bool first = InLimits(point[0], firstMin, firstMax, firstNoMin, firstNoMax);
    bool second = InLimits(point[1], secondMin, secondMax, secondNoMin, secondNoMax);
    if (first != true || second != true)
        return false;

    ArrayAdd(items, item, Unknown_1402ff420);
    ArrayAdd(values, value, TArrayFloatResizeGrow);
    if (!(item->flags & 1))
        ArrayAdd(flagged, false, Unknown_14027e480);
    else
        ArrayAdd(flagged, true, Unknown_14027e480);
    bool result = Unknown_14073e8e0(item, true);
    ArrayAdd(results, result, Unknown_14027e480);
    count++;
    return true;
}
