// address: 0x1404992c0
// name: Unknown_1404992c0
// attempt: 19 of 62 bytes right, 12 of 17 instructions match
// No known name and no clue which class this belongs to (called by AShiroActor::execretName, which ignores
// its return value's origin). It builds a TArray<wchar_t> holding L"Seba": Num=5, allocates Data via
// TArrayWCharResizeGrow, copies 10 bytes ("Seba\\0") into it, returns the array pointer. The first parameter
// is unused.
// NullPtr is an inlined helper: returning nullptr compiles to xor eax,eax, which is what the game emits
// for clearing the array's Data pointer.
// uses: TArrayWCharResizeGrow = 0x1402380b0
// uses: FMemoryCopy = 0x1404d4ff0
// uses: SebaText = 0x141f9da48
#include "core.h"

static inline wchar_t* NullPtr()
{
    return nullptr;
}

void TArrayWCharResizeGrow(TArray<wchar_t>* array, int32 unused);
void FMemoryCopy(void* dest, const void* src, uint64 size);
extern const wchar_t SebaText[];

void* Unknown_1404992c0(void*, TArray<wchar_t>* out)
{
    uint8* p = (uint8*)out;
    *(uint64*)(p + 8) = 5;
    out->Data = NullPtr();
    TArrayWCharResizeGrow(out, 0);
    FMemoryCopy(out->Data, SebaText, 10);
    return out;
}
