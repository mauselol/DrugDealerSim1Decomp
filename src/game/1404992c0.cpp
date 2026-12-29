// address: 0x1404992c0
// name: AShiroActor_retName
// uses: TArrayWCharResizeGrow = 0x1402380b0
// uses: FMemoryCopy = 0x1404d4ff0
// uses: SebaText = 0x141f9da48
#include "core.h"

void TArrayWCharResizeGrow(TArray<wchar_t>* array, int32 unused);
void* FMemoryCopy(void* dst, const void* src, uint64 size);
extern const wchar_t SebaText[];

void* AShiroActor_retName(void*, TArray<wchar_t>* out)
{
    out->Num = 5;
    out->Max = 0;
    out->Data = nullptr;
    TArrayWCharResizeGrow(out, 0);
    FMemoryCopy(out->Data, SebaText, 10);
    return out;
}
