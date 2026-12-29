// address: 0x140465270
// name: USDB_BodyHealth_Constructor
// uses: Unknown_14072dc20 = 0x14072dc20
// uses: VTable_141fa1730 = 0x141fa1730
// uses: FNameConstruct = 0x1405b4190
// uses: NewObjectEmptyNameError = 0x140731190
// uses: EB_BodyHealth_StaticClass = 0x1404a14e0
// uses: EB_Spirit_StaticClass = 0x1404a23e0
// uses: EB_Perception_StaticClass = 0x1404a1960
// uses: EB_BrainFuncs_StaticClass = 0x1404a1720
// uses: EB_Physical_StaticClass = 0x1404a1d80
// uses: StaticConstructObject_Internal = 0x1407462c0
#include "core.h"

void Unknown_14072dc20(void* self);
extern void* VTable_141fa1730[];
FName* FNameConstruct(FName* outName, const wchar_t* name, int32 findType);
void NewObjectEmptyNameError(void* outer, const wchar_t* message);
void* EB_BodyHealth_StaticClass();
void* EB_Spirit_StaticClass();
void* EB_Perception_StaticClass();
void* EB_BrainFuncs_StaticClass();
void* EB_Physical_StaticClass();
void* StaticConstructObject_Internal(void* cls, void* outer, FName name, uint32 flags,
                                     uint32 internalFlags, void* templateObj, bool copyTransients,
                                     void* instanceGraph, bool assumeTemplateIsArchetype);

struct Unknown_140465270Object
{
    void* vtable;
    uint8 unknown_08[0x20];
    void* bodyHealth;
    void* spirit;
    void* perception;
    void* brainFuncs;
    void* physical;
};

static __forceinline void* CreateDefaultSubobject(void* outer, const wchar_t* nameStr, void* (*staticClass)())
{
    FName tempName;
    FName name = *FNameConstruct(&tempName, nameStr, 1);
    if (*(uint64*)&name == 0)
    {
        NewObjectEmptyNameError(
            outer, L"NewObject with empty name can't be used to create default subobjects (inside of UObject derived class "
                   L"constructor) as it produces inconsistent object names. Use ObjectInitializer.CreateDefaultSuobject<> "
                   L"instead.");
    }
    void* cls = staticClass();
    return StaticConstructObject_Internal(cls, outer, name, 0, 0, 0, false, 0, false);
}

Unknown_140465270Object* USDB_BodyHealth_Constructor(Unknown_140465270Object* self)
{
    Unknown_14072dc20(self);
    self->vtable = VTable_141fa1730;
    self->bodyHealth = CreateDefaultSubobject(self, L"BodyHealthData", EB_BodyHealth_StaticClass);
    self->spirit = CreateDefaultSubobject(self, L"SpirithData", EB_Spirit_StaticClass);
    self->perception = CreateDefaultSubobject(self, L"PerceptionData", EB_Perception_StaticClass);
    self->brainFuncs = CreateDefaultSubobject(self, L"BrainFuncsData", EB_BrainFuncs_StaticClass);
    self->physical = CreateDefaultSubobject(self, L"PhysicalData", EB_Physical_StaticClass);
    return self;
}
