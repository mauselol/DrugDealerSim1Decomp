// address: 0x140468960
// name: Unknown_140468960Class::Unknown_140468960
// uses: Unknown_1402ff420 = 0x1402ff420
#include "core.h"

void Unknown_1402ff420(void* arr, int32 prevNum);

static inline void AddPointer(TArray<void*>* arr, void* item)
{
    int32 index = arr->Num++;
    if (arr->Num > arr->Max)
        Unknown_1402ff420(arr, index);
    arr->Data[index] = item;
}

struct Unknown_140468960Class
{
    int32 unknown_00;
    int32 count;
    TArray<void*> items;

    void Unknown_140468960(void* item);
};

void Unknown_140468960Class::Unknown_140468960(void* item)
{
    AddPointer(&items, item);
    count++;
}
