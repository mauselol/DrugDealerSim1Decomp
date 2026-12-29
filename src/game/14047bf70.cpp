// address: 0x14047bf70
// name: USDB_BodyHealth_InitBucketAsMinClamp
#include "core.h"

static inline void Zero(uint8* p, int32 offset)
{
    *(int32*)(p + offset) = 0;
    *(int32*)(p + offset + 4) = 0;
}

void USDB_BodyHealth_InitBucketAsMinClamp(void* self)
{
    uint8** parts = (uint8**)((uint8*)self + 0x28);
    uint8* p = parts[0];
    Zero(p, 0x100); Zero(p, 0x108); Zero(p, 0x110); Zero(p, 0x118);
    p = parts[1];
    Zero(p, 0x100); Zero(p, 0x108); Zero(p, 0x110);
    p = parts[2];
    Zero(p, 0x100); Zero(p, 0x108); Zero(p, 0x110); Zero(p, 0x118);
    *(float*)(p + 0x120) = 0.5f;
    *(float*)(p + 0x124) = 0.65f;
    *(float*)(p + 0x128) = 0.0f;
    Zero(p, 0x12c); Zero(p, 0x134); Zero(p, 0x13c); Zero(p, 0x144); Zero(p, 0x14c);
    p = parts[3];
    *(float*)(p + 0x100) = 0.2f;
    *(float*)(p + 0x104) = 0.0f;
    Zero(p, 0x108);
    p = parts[4];
    *(float*)(p + 0x100) = 0.7f;
    *(float*)(p + 0x104) = 0.45f;
    *(float*)(p + 0x108) = 0.0f;
    Zero(p, 0x10c);
}
