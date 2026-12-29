// address: 0x140463f00
// name: UAbsorbedSubstanceComp_Constructor
// uses: Unknown_14073aa70 = 0x14073aa70
// uses: Unknown_14126f590 = 0x14126f590
// uses: VTable_141fa2d28 = 0x141fa2d28
// uses: VTable_141fa2318 = 0x141fa2318
// uses: FNameConstruct = 0x1405b4190
// uses: ConstructSubobject = 0x1406ff620
// uses: EB_BaseFactors_StaticClass = 0x1404a1330
// uses: EB_BodyHealth_StaticClass = 0x1404a14e0
// uses: EB_Spirit_StaticClass = 0x1404a23e0
// uses: EB_Perception_StaticClass = 0x1404a1960
// uses: EB_BrainFuncs_StaticClass = 0x1404a1720
// uses: EB_Physical_StaticClass = 0x1404a1d80
#include "core.h"

void* Unknown_14073aa70(void* self);
void Unknown_14126f590(void* self, void* arg);
extern uint64 VTable_141fa2d28;
extern uint64 VTable_141fa2318;
FName* FNameConstruct(FName* outName, const wchar_t* name, int32 findType);
void* ConstructSubobject(void* outer, uint64 name, void* clsA, void* clsB, bool a, bool b, bool c);
void* EB_BaseFactors_StaticClass();
void* EB_BodyHealth_StaticClass();
void* EB_Spirit_StaticClass();
void* EB_Perception_StaticClass();
void* EB_BrainFuncs_StaticClass();
void* EB_Physical_StaticClass();

static inline void AddFactors(void* self, uint8* slot, const wchar_t* label, void* (*staticClass)(), int32 innerType,
                              int32 propertiesCount)
{
    FName tmp;
    uint64 name = *(uint64*)FNameConstruct(&tmp, label, 1);
    void* cls = staticClass();
    uint8* factors = (uint8*)ConstructSubobject(self, name, cls, cls, true, false, false);
    *(void**)slot = factors;
    *(int32*)(factors + 0xf0) = innerType;
    *(int32*)(factors + 0xf4) = propertiesCount;
}

void* UAbsorbedSubstanceComp_Constructor(void* self)
{
    uint8* p = (uint8*)self;
    void* first = Unknown_14073aa70(self);
    Unknown_14126f590(self, first);
    p[0x3c] &= ~2;
    *(void**)p = (void*)&VTable_141fa2d28;
    *(void**)(p + 0x28) = (void*)&VTable_141fa2318;
    *(float*)(p + 0x11c) = 1.0f;
    *(float*)(p + 0x120) = 0.0f;
    *(int32*)(p + 0x124) = 1;
    *(uint64*)(p + 0x0f0) = 0;
    *(uint64*)(p + 0x0f8) = 0;
    *(uint64*)(p + 0x100) = 0;
    *(uint64*)(p + 0x108) = 0;
    *(uint64*)(p + 0x110) = 0;
    *(int32*)(p + 0x118) = 0;
    *(uint16*)(p + 0x128) = 0;
    *(uint64*)(p + 0x130) = 0;
    *(uint64*)(p + 0x138) = 0;
    *(uint64*)(p + 0x140) = 0;
    *(uint64*)(p + 0x148) = 0;
    *(uint64*)(p + 0x150) = 0;
    *(uint64*)(p + 0x158) = 0;
    *(uint64*)(p + 0x160) = 0;
    *(int32*)(p + 0x168) = 0;

    AddFactors(self, p + 0x130, L"TempCalcBaseFactors", EB_BaseFactors_StaticClass, 1, 0x14);
    AddFactors(self, p + 0x138, L"TempCalcHealthFactors", EB_BodyHealth_StaticClass, 2, 0x14);
    AddFactors(self, p + 0x140, L"TempCalcSpiritFactors", EB_Spirit_StaticClass, 3, 0xa);
    AddFactors(self, p + 0x148, L"TempCalcPerceptionFactors", EB_Perception_StaticClass, 4, 0x19);
    AddFactors(self, p + 0x150, L"TempCalcBrainFuncsFactors", EB_BrainFuncs_StaticClass, 5, 0x14);
    AddFactors(self, p + 0x158, L"TempCalcPhysicalFactors", EB_Physical_StaticClass, 6, 0xa);
    return self;
}
