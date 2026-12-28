// address: 0x140464300
// name: Unknown_140464300
// uses: Unknown_14073aa70 = 0x14073aa70
// uses: Unknown_14126f590 = 0x14126f590
// uses: VTable_141fa48c0 = 0x141fa48c0
// uses: VTable_141fa4c78 = 0x141fa4c78
// uses: FNameConstruct = 0x1405b4190
// uses: ConstructSubobject = 0x1406ff620
// uses: Unknown_1404a6910 = 0x1404a6910
#include "core.h"

void* Unknown_14073aa70(void* self);
void Unknown_14126f590(void* self, void* arg);
extern uint64 VTable_141fa48c0;
extern uint64 VTable_141fa4c78;
FName* FNameConstruct(FName* outName, const wchar_t* name, int32 findType);
void* ConstructSubobject(void* outer, uint64 name, void* clsA, void* clsB, bool a, bool b, bool c);
void* Unknown_1404a6910();

// A constructor of a class that is not known, so the fields are bare offsets.
void* Unknown_140464300(void* self)
{
    uint8* p = (uint8*)self;
    void* first = Unknown_14073aa70(self);
    Unknown_14126f590(self, first);
    *(void**)p = (void*)&VTable_141fa48c0;
    *(void**)(p + 0x28) = (void*)&VTable_141fa4c78;
    *(int32*)(p + 0xf0) = 0x30;
    *(uint64*)(p + 0x110) = 0;
    *(uint64*)(p + 0x118) = 0;
    *(uint64*)(p + 0x120) = 0;
    *(uint8*)(p + 0x130) = 0;
    *(uint64*)(p + 0x138) = 0;
    *(int32*)(p + 0x140) = 0;
    *(uint64*)(p + 0x148) = 0;
    *(uint64*)(p + 0x150) = 0;
    *(uint64*)(p + 0x158) = 0;
    *(uint64*)(p + 0x160) = 0;
    *(uint64*)(p + 0x168) = 0;
    *(uint64*)(p + 0x170) = 0;
    *(uint64*)(p + 0x178) = 0;
    *(uint64*)(p + 0x180) = 0;
    *(uint64*)(p + 0x188) = 0;
    *(uint64*)(p + 0x190) = 0;
    *(uint64*)(p + 0x198) = 0;
    *(uint64*)(p + 0x1a0) = 0;
    *(uint64*)(p + 0x1a8) = 0;
    *(uint64*)(p + 0x1b0) = 0;
    *(uint64*)(p + 0x1b8) = 0;
    *(uint64*)(p + 0x1c0) = 0;
    *(uint64*)(p + 0x1c8) = 0;
    *(uint64*)(p + 0x1d0) = 0;
    *(uint64*)(p + 0x1d8) = 0;
    *(uint64*)(p + 0x1e0) = 0;
    *(uint64*)(p + 0x1e8) = 0;
    *(uint64*)(p + 0x1f0) = 0;
    *(uint64*)(p + 0x1f8) = 0;
    *(uint64*)(p + 0x200) = 0;
    *(uint64*)(p + 0x208) = 0;
    *(uint64*)(p + 0x210) = 0;
    *(uint64*)(p + 0x218) = 0;
    *(uint64*)(p + 0x220) = 0;
    *(uint64*)(p + 0x228) = 0;
    *(uint64*)(p + 0x230) = 0;
    *(uint64*)(p + 0x238) = 0;
    *(uint64*)(p + 0x240) = 0;
    *(uint64*)(p + 0x248) = 0;
    *(uint64*)(p + 0x250) = 0;
    *(uint64*)(p + 0x258) = 0;
    *(uint64*)(p + 0x260) = 0;
    *(uint64*)(p + 0x268) = 0;
    *(uint64*)(p + 0x270) = 0;
    *(uint64*)(p + 0x278) = 0;
    *(uint64*)(p + 0x280) = 0;
    *(uint64*)(p + 0x288) = 0;
    *(uint64*)(p + 0x290) = 0;
    *(uint64*)(p + 0x298) = 0;
    *(uint64*)(p + 0x2a0) = 0;
    *(uint64*)(p + 0x2a8) = 0;
    *(uint64*)(p + 0x2b0) = 0;
    *(uint64*)(p + 0x2b8) = 0;
    *(uint64*)(p + 0x2c0) = 0;
    *(uint64*)(p + 0x2c8) = 0;
    *(uint64*)(p + 0x2d0) = 0;
    *(uint64*)(p + 0x2d8) = 0;
    *(uint64*)(p + 0x2e0) = 0;
    *(uint64*)(p + 0x2e8) = 0;
    *(uint64*)(p + 0x2f0) = 0;
    *(int32*)(p + 0x300) = 0;
    *(uint64*)(p + 0x308) = 0;
    *(uint64*)(p + 0x310) = 0;
    *(uint64*)(p + 0x318) = 0;
    *(uint64*)(p + 0x320) = 0;
    *(uint64*)(p + 0x328) = 0;
    *(int32*)(p + 0x108) = 0x16;
    *(int32*)(p + 0x10c) = 0x23;
    *(float*)(p + 0x128) = 0.1f;
    *(float*)(p + 0x12c) = 22.5f;
    p[0x3c] |= 2;
    *(uint64*)(p + 0x330) = 0;
    *(uint64*)(p + 0x338) = 0;
    *(uint64*)(p + 0x340) = 0;
    *(uint64*)(p + 0x348) = 0;
    *(uint64*)(p + 0x350) = 0;
    *(int32*)(p + 0x358) = 0;
    *(uint8*)(p + 0x35c) = 0;
    *(uint64*)(p + 0x390) = 0;
    *(uint64*)(p + 0x398) = 0;
    *(uint64*)(p + 0x3a0) = 0;
    *(int32*)(p + 0x3a8) = 0;
    *(int32*)(p + 0x3ac) = 0x30;
    *(uint64*)(p + 0x3b0) = 0xc;
    *(uint64*)(p + 0x3b8) = 0;
    *(uint64*)(p + 0x3c0) = 0;
    *(int32*)(p + 0x3c8) = 0;

    FName tmp;
    uint64 name = *(uint64*)FNameConstruct(&tmp, L"BaseAstralSettings", 1);
    void* cls = Unknown_1404a6910();
    *(void**)(p + 0xf8) = ConstructSubobject(self, name, cls, cls, true, false, false);
    return self;
}
