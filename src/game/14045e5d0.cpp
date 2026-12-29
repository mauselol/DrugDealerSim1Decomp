// address: 0x14045e5d0
// name: AActiveSubstance_Constructor
// uses: Unknown_141174200 = 0x141174200
// uses: VTable_141fa1968 = 0x141fa1968
// uses: FNameConstruct = 0x1405b4190
// uses: ConstructSubobject = 0x1406ff620
// uses: EB_BaseFactors_StaticClass = 0x1404a1330
// uses: EB_BodyHealth_StaticClass = 0x1404a14e0
// uses: EB_Spirit_StaticClass = 0x1404a23e0
// uses: EB_Perception_StaticClass = 0x1404a1960
// uses: EB_BrainFuncs_StaticClass = 0x1404a1720
// uses: EB_Physical_StaticClass = 0x1404a1d80
#include "types/AActiveSubstance.h"

void* Unknown_141174200(void* self);
extern void* VTable_141fa1968[];
FName* FNameConstruct(FName* outName, const wchar_t* name, int32 findType);
void* ConstructSubobject(void* outer, uint64 name, void* clsA, void* clsB, bool a, bool b, bool c);
void* EB_BaseFactors_StaticClass();
void* EB_BodyHealth_StaticClass();
void* EB_Spirit_StaticClass();
void* EB_Perception_StaticClass();
void* EB_BrainFuncs_StaticClass();
void* EB_Physical_StaticClass();

template <class T>
static __forceinline void CreateImpact(AActiveSubstance* self, T*& field, const wchar_t* name, void* (*staticClass)())
{
    if (!field)
    {
        FName tmp;
        uint64 id = *(uint64*)FNameConstruct(&tmp, name, 1);
        void* cls = staticClass();
        field = (T*)ConstructSubobject(self, id, cls, cls, true, false, false);
    }
}

AActiveSubstance* AActiveSubstance_Constructor(AActiveSubstance* self)
{
    Unknown_141174200(self);
    ((uint8*)self)[0x34] &= 0xfd;
    *(void**)self = VTable_141fa1968;
    self->substanceName = FName();
    auto& innerIndex = self->innerIndex;
    innerIndex = 0;
    float& neutralPurityPoint = self->neutralPurityPoint;
    neutralPurityPoint = 0.5f;
    self->goodPurityPoint = 0.85f;
    self->neutralQualityPoint = 0.5f;
    self->goodQualityPoint = 0.85f;
    self->fullToleranceAchiveIn = 100.0f;
    self->maxToleranceFactor = 0.7f;
    self->fullAddictionAchiveIn = 100.0f;
    self->toleranceRecoveryDays = 5.0f;
    self->addictionRecoveryDays = 10.0f;
    self->pruityDebug = 0.0f;
    self->qualityDebug = 0.0f;
    CreateImpact(self, self->BaseFactors, L"BaseFactors", EB_BaseFactors_StaticClass);
    CreateImpact(self, self->BodyFastImpact, L"BodyFastImpact", EB_BodyHealth_StaticClass);
    CreateImpact(self, self->BodyAddictionImpact, L"BodyAddictionImpact", EB_BodyHealth_StaticClass);
    CreateImpact(self, self->BodyExcretionImpact, L"BodyExcretionImpact", EB_BodyHealth_StaticClass);
    CreateImpact(self, self->SpiritFastImpact, L"SpiritFastImpact", EB_Spirit_StaticClass);
    CreateImpact(self, self->SpiritAddictionImpact, L"SpiritAddictionImpact", EB_Spirit_StaticClass);
    CreateImpact(self, self->SpiritExcretionImpact, L"SpiritExcretionImpact", EB_Spirit_StaticClass);
    CreateImpact(self, self->PerceptionFastImpact, L"PerceptionFastImpact", EB_Perception_StaticClass);
    CreateImpact(self, self->PerceptionAddictionImpact, L"PerceptionAddictionImpact", EB_Perception_StaticClass);
    CreateImpact(self, self->PerceptionExcretionImpact, L"PerceptionExcretionImpact", EB_Perception_StaticClass);
    CreateImpact(self, self->BrainFuncsFastImpact, L"BrainFuncsFastImpact", EB_BrainFuncs_StaticClass);
    CreateImpact(self, self->BrainFuncsAddictionImpact, L"BrainFuncsAddictionImpact", EB_BrainFuncs_StaticClass);
    CreateImpact(self, self->BrainFuncsExcretionImpact, L"BrainFuncsExcretionImpact", EB_BrainFuncs_StaticClass);
    CreateImpact(self, self->PhysicalFastImpact, L"PhysicalFastImpact", EB_Physical_StaticClass);
    CreateImpact(self, self->PhysicalAddictionImpact, L"PhysicalAddictionImpact", EB_Physical_StaticClass);
    CreateImpact(self, self->PhysicalExcretionImpact, L"PhysicalExcretionImpact", EB_Physical_StaticClass);
    return self;
}
