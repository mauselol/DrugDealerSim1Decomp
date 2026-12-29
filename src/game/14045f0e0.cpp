// address: 0x14045f0e0
// name: AHealthTestActor_Constructor
// uses: Unknown_141174200 = 0x141174200
// uses: VTable_141fa1968 = 0x141fa1968
// uses: FNameConstruct = 0x1405b4190
// uses: HumanoidComponent_StaticClass = 0x1404a1150
// uses: ConstructSubobject = 0x1406ff620
#include "core.h"

void* Unknown_141174200(void* self);
extern void* VTable_141fa1968[];
FName* FNameConstruct(FName* outName, const wchar_t* name, int32 findType);
void* HumanoidComponent_StaticClass();
void* ConstructSubobject(void* outer, uint64 name, void* clsA, void* clsB, bool a, bool b, bool c);

void* AHealthTestActor_Constructor(void* self)
{
    uint8* p = (uint8*)self;
    Unknown_141174200(self);
    p[0x34] |= 2;
    *(void**)p = VTable_141fa1968;
    FName tmp;
    uint64 name = *(uint64*)FNameConstruct(&tmp, L"HumanHealthSystem", 1);
    void* cls = HumanoidComponent_StaticClass();
    *(void**)(p + 0x328) = ConstructSubobject(self, name, cls, cls, true, false, false);
    return self;
}
