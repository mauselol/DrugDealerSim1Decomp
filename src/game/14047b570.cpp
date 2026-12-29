// address: 0x14047b570
// name: UEB_Perception_InitAsFactor
// The native tables also use this implementation for UEB_Perception::InitAsValuesStorage.
#include "core.h"

void UEB_Perception_InitAsFactor(void* self)
{
    uint8* p = (uint8*)self;
    *(float*)(p + 0x120) = 1.0f;
    *(int32*)(p + 0x100) = 0;
    *(int32*)(p + 0x104) = 0;
    *(int32*)(p + 0x108) = 0;
    *(int32*)(p + 0x10c) = 0;
    *(int32*)(p + 0x110) = 0;
    *(int32*)(p + 0x114) = 0;
    *(int32*)(p + 0x118) = 0;
    *(int32*)(p + 0x11c) = 0;
    *(int32*)(p + 0x12c) = 0;
    *(int32*)(p + 0x130) = 0;
    *(int32*)(p + 0x134) = 0;
    *(int32*)(p + 0x138) = 0;
    *(int32*)(p + 0x13c) = 0;
    *(int32*)(p + 0x140) = 0;
    *(int32*)(p + 0x144) = 0;
    *(int32*)(p + 0x148) = 0;
    *(int32*)(p + 0x14c) = 0;
    *(int32*)(p + 0x150) = 0;
    *(float*)(p + 0x124) = 1.0f;
    *(int32*)(p + 0x128) = 0;
}
