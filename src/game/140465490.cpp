// address: 0x140465490
// name: USDB_BodyHealthComp_Constructor
// uses: Unknown_14073aa70 = 0x14073aa70
// uses: Unknown_14126f590 = 0x14126f590
// uses: VTable_141fa1f60 = 0x141fa1f60
// uses: VTable_141fa2318 = 0x141fa2318
// uses: FNameConstruct = 0x1405b4190
// uses: EB_BodyHealth_StaticClass = 0x1404a14e0
// uses: EB_Spirit_StaticClass = 0x1404a23e0
// uses: EB_Perception_StaticClass = 0x1404a1960
// uses: EB_BrainFuncs_StaticClass = 0x1404a1720
// uses: EB_Physical_StaticClass = 0x1404a1d80
// uses: ConstructSubobject = 0x1406ff620
#include "core.h"

void* Unknown_14073aa70(void* self);
void Unknown_14126f590(void* self, void* arg);
extern uint64 VTable_141fa1f60;
extern uint64 VTable_141fa2318;
FName* FNameConstruct(FName* outName, const wchar_t* name, int32 findType);
void* EB_BodyHealth_StaticClass();
void* EB_Spirit_StaticClass();
void* EB_Perception_StaticClass();
void* EB_BrainFuncs_StaticClass();
void* EB_Physical_StaticClass();
void* ConstructSubobject(void* outer, uint64 name, void* clsA, void* clsB, bool a, bool b, bool c);

void* USDB_BodyHealthComp_Constructor(void* self)
{
    uint8* p = (uint8*)self;
    void* first = Unknown_14073aa70(self);
    Unknown_14126f590(self, first);
    p[0x3c] &= 0xfd;
    *(void**)p = (void*)&VTable_141fa1f60;
    *(void**)(p + 0x28) = (void*)&VTable_141fa2318;

    FName tmp;
    uint64 name = *(uint64*)FNameConstruct(&tmp, L"BodyHealthData", 1);
    void* cls = EB_BodyHealth_StaticClass();
    *(void**)(p + 0xf0) = ConstructSubobject(self, name, cls, cls, true, false, false);

    name = *(uint64*)FNameConstruct(&tmp, L"SpirithData", 1);
    cls = EB_Spirit_StaticClass();
    *(void**)(p + 0xf8) = ConstructSubobject(self, name, cls, cls, true, false, false);

    name = *(uint64*)FNameConstruct(&tmp, L"PerceptionData", 1);
    cls = EB_Perception_StaticClass();
    *(void**)(p + 0x100) = ConstructSubobject(self, name, cls, cls, true, false, false);

    name = *(uint64*)FNameConstruct(&tmp, L"BrainFuncsData", 1);
    cls = EB_BrainFuncs_StaticClass();
    *(void**)(p + 0x108) = ConstructSubobject(self, name, cls, cls, true, false, false);

    name = *(uint64*)FNameConstruct(&tmp, L"PhysicalData", 1);
    cls = EB_Physical_StaticClass();
    *(void**)(p + 0x110) = ConstructSubobject(self, name, cls, cls, true, false, false);
    return self;
}
