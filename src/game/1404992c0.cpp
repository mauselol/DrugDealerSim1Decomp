// address: 0x1404992c0
// name: Unknown_1404992c0
// No known name and no clue which class this belongs to (called by AShiroActor::execretName, which ignores
// its return value's origin). It builds a TArray<wchar_t> holding L"Seba": Num=5, allocates Data via
// TArrayWCharResizeGrow, copies 10 bytes ("Seba\\0") into it, returns the array pointer. The first parameter
// is unused.
// uses: TArrayWCharResizeGrow = 0x1402380b0
// uses: FMemoryCopy = 0x1404d4ff0
// uses: SebaText = 0x141f9da48
#include "core.h"

void TArrayWCharResizeGrow(TArray<wchar_t>* array, int32 unused);
void* FMemoryCopy(void* dst, const void* src, uint64 size);
extern const wchar_t SebaText[];

void* Unknown_1404992c0(void*, TArray<wchar_t>* out)
{
    out->Num = 5;
    out->Max = 0;
    out->Data = nullptr;
    TArrayWCharResizeGrow(out, 0);
    FMemoryCopy(out->Data, SebaText, 10);
    return out;
}
