// address: 0x14047b5d0
// name: UEB_Physical_InitAsFactor
// The native tables also use this implementation for UEB_Physical::InitAsValuesStorage.
#include "core.h"

void UEB_Physical_InitAsFactor(void* context)
{
    uint8* p = static_cast<uint8*>(context);
    *(float*)(p + 0x100) = 1.0f;
    *(int32*)(p + 0x10c) = 0;
    *(int32*)(p + 0x110) = 0;
    *(float*)(p + 0x104) = 1.0f;
    *(int32*)(p + 0x108) = 0;
}
