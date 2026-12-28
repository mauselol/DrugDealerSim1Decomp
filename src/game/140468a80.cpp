// address: 0x140468a80
// name: Unknown_140468a80
// uses: FCString_Stricmp = 0x1402e0990
// uses: TArrayFStringResizeGrow = 0x140246b70
// uses: FStringCopyConstruct = 0x14024f5d0
// uses: FMemoryFree = 0x1404ec100
#include "core.h"

int32 FCString_Stricmp(const wchar_t* a, const wchar_t* b);
void TArrayFStringResizeGrow(TArray<FString>* arr, int32 prevNum);
void FStringCopyConstruct(FString* dest, const FString& source);
void FMemoryFree(void* ptr);

static __forceinline const wchar_t* Chars(const FString& s)
{
    return s.Text.Num ? s.Text.Data : L"";
}

void Unknown_140468a80(TArray<FString>* arr, FString* value)
{
    for (const FString& s : *arr)
    {
        if (FCString_Stricmp(Chars(s), Chars(*value)) == 0)
        {
            goto done;
        }
    }
    {
        int32 index = arr->Num++;
        if (arr->Num > arr->Max)
        {
            TArrayFStringResizeGrow(arr, index);
        }
        FStringCopyConstruct(&arr->Data[index], *value);
    }
done:
    // The game takes the string by value and frees it here.
    if (value->Text.Data) FMemoryFree(value->Text.Data);
}
