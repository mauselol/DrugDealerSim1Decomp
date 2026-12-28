// address: 0x1404627f0
// name: Unknown_1404627f0
// attempt: 42 of 252 bytes right, 39 of 42 instructions match
// uses: Unknown_141174200 = 0x141174200
// uses: VTable_141fa8f10 = 0x141fa8f10
#include "core.h"

struct Unknown_1404627f0_Object
{
    void* vtable;                                               // 0x0
    uint8 unknown_008[0x2c];
    uint8 flag0 : 1;                                            // 0x34
    uint8 flag1 : 1;
    uint8 unknown_035[0x2f3];
    int32 value328;
    float value32c;
    float value330;
    uint8 unknown_334[0x4];
    int64 value338;
    int64 value340;
    uint8 unknown_348[0x8];
    uint8 value350;
    uint8 unknown_351[0x7];
    int64 value358;
    int32 value360;
    uint8 unknown_364[0x4];
    int64 value368;
    int64 value370;
    int64 value378;
    int64 value380;
    int64 value388;
    int64 value390;
    int64 value398;
    int64 value3a0;
    int64 value3a8;
    int64 value3b0;
    int32 value3b8;
    uint8 unknown_3bc[0x4];
    int64 value3c0;
    int64 value3c8;
    int64 value3d0;
    int64 value3d8;
    int64 value3e0;
    int64 value3e8;
    int64 value3f0;
    int64 value3f8;
    int32 value400;
    uint8 value404;
    uint8 unknown_405[0x23];
    int32 value428;
};

void Unknown_141174200(void* self);
extern uint64 VTable_141fa8f10;

Unknown_1404627f0_Object* Unknown_1404627f0(Unknown_1404627f0_Object* p)
{
    Unknown_141174200(p);
    p->value328 = 0x30;
    p->vtable = &VTable_141fa8f10;
    p->flag1 = 1;
    p->value338 = 0;
    p->value340 = 0;
    p->value350 = 0;
    p->value358 = 0;
    p->value360 = 0;
    p->value368 = 0;
    p->value370 = 0;
    p->value378 = 0;
    p->value380 = 0;
    p->value388 = 0;
    p->value390 = 0;
    p->value398 = 0;
    p->value3a0 = 0;
    p->value3a8 = 0;
    p->value3b0 = 0;
    p->value3b8 = 0;
    p->value3c0 = 0;
    p->value3c8 = 0;
    p->value3d0 = 0;
    p->value3d8 = 0;
    p->value3e0 = 0;
    p->value3e8 = 0;
    p->value3f0 = 0;
    p->value3f8 = 0;
    p->value400 = 0;
    p->value404 = 0;
    p->value428 = 0;
    p->value32c = 9.0f;
    p->value330 = 21.0f;
    return p;
}
