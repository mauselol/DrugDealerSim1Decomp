// address: 0x140460250
// name: ASeasonProfile_Constructor
// uses: Unknown_141174200 = 0x141174200
// uses: VTable_141fa1968 = 0x141fa1968
// uses: FNameConstruct = 0x1405b4190
// uses: UAirComponent_StaticClass = 0x140499b90
// uses: Unknown_1404a6910 = 0x1404a6910
// uses: ConstructSubobject = 0x1406ff620
#include "core.h"

void* Unknown_141174200(void* self);
extern void* VTable_141fa1968[];
FName* FNameConstruct(FName* outName, const wchar_t* name, int32 findType);
void* UAirComponent_StaticClass();
void* Unknown_1404a6910();
void* ConstructSubobject(void* outer, uint64 name, void* clsA, void* clsB, bool a, bool b, bool c);

void* ASeasonProfile_Constructor(void* self)
{
    uint8* p = (uint8*)self;
    Unknown_141174200(self);
    p[0x34] |= 2;
    *(void**)p = VTable_141fa1968;
    *(float*)(p + 0x328) = 1.0f;
    *(float*)(p + 0x340) = 0.5f;
    *(float*)(p + 0x344) = 0.3f;
    *(float*)(p + 0x348) = 0.0f;
    *(int32*)(p + 0x34c) = 0;
    p[0x670] = 0;
    *(int32*)(p + 0x674) = 0;

    FName tmp;
    uint64 name = *(uint64*)FNameConstruct(&tmp, L"AIR", 1);
    void* cls = UAirComponent_StaticClass();
    *(void**)(p + 0x330) = ConstructSubobject(self, name, cls, cls, true, false, false);

    name = *(uint64*)FNameConstruct(&tmp, L"SUN", 1);
    cls = Unknown_1404a6910();
    *(void**)(p + 0x338) = ConstructSubobject(self, name, cls, cls, true, false, false);
    return self;
}
