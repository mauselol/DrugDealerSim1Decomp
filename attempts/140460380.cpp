// address: 0x140460380
// name: ASubstancesAndEffects_Constructor
// attempt: 377 of 3812 bytes right, 244 of 814 instructions match
// uses: ResizeBitArray = 0x140245dd0
// uses: ResizeSetElements = 0x140246e60
// uses: Unknown_14045dca0 = 0x14045dca0
// uses: Unknown_140466f20 = 0x140466f20
// uses: sub_140467110 = 0x140467110
// uses: EmptySetElements = 0x1404746d0
// uses: USDB_BodyHealthComp_InitBucketAsFactors = 0x14047bc60
// uses: USDB_BodyHealthComp::InitBucketAsMinClamp = 0x14047be50
// uses: USDB_BodyHealthComp_InitBucketAsMinClamp = 0x14047c040
// uses: sub_1404a6220 = 0x1404a6220
// uses: FMemoryFree = 0x1404ec100
// uses: FNameConstruct = 0x1405b4190
// uses: ConstructSubobject = 0x1406ff620
// uses: Unknown_141174200 = 0x141174200
// uses: VTable_141fa6670 = 0x141fa6670
#include "types/ASubstancesAndEffects.h"
#include "types/USDB_BodyHealthComp.h"

struct Unknown_14047c040Class;
void USDB_BodyHealthComp_InitBucketAsFactors(USDB_BodyHealthComp* self);
void USDB_BodyHealthComp_InitBucketAsMinClamp(Unknown_14047c040Class* self);

struct FSetLayout
{
    TArray<void> Elements;
    FAllocationBits Flags;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    int32 InlineHash;
    int32* SecondaryHash;
    int32 HashSize;
};

void* Unknown_141174200(void* self);
extern uint64 VTable_141fa6670;
FName* FNameConstruct(FName* outName, const wchar_t* name, int32 findType);
void* ConstructSubobject(void* outer, uint64 name, void* clsA, void* clsB, bool a, bool b, bool c);
void* sub_1404a6220();
void ResizeSetElements(void* elements, int32 prevNum);
void ResizeBitArray(FAllocationBits* bits, int32 prevMax);
void Unknown_14045dca0(FAllocationBits* bits, bool value, int32 numBits);
void* sub_140467110(void* to, void* from);
void EmptySetElements(void* set, int32 newMax);
void Unknown_140466f20(void* to, void* from);
void FMemoryFree(void* ptr);

static __forceinline void InitSet(FSetLayout& s)
{
    s.Elements.Data = nullptr;
    s.Elements.Num = 0;
    s.Elements.Max = 0;
    s.Flags.SecondaryData = nullptr;
    s.Flags.NumBits = 0;
    s.Flags.MaxBits = 0;
    s.FirstFreeIndex = -1;
    s.NumFreeIndices = 0;
    s.SecondaryHash = nullptr;
    s.HashSize = 0;
}

static __forceinline void MoveHash(FSetLayout& to, FSetLayout& from)
{
    if (!from.SecondaryHash)
        to.InlineHash = from.InlineHash;
    if (to.SecondaryHash)
        FMemoryFree(to.SecondaryHash);
    to.SecondaryHash = from.SecondaryHash;
    from.SecondaryHash = nullptr;
    to.HashSize = from.HashSize;
    from.HashSize = 0;
}

static __forceinline void ResetSet16(void* setPtr)
{
    FSetLayout& dst = *reinterpret_cast<FSetLayout*>(setPtr);
    FSetLayout empty;
    InitSet(empty);
    if (&dst != &empty)
    {
        sub_140467110(&dst, &empty);
        MoveHash(dst, empty);
    }
    empty.HashSize = 0;
    empty.Elements.Num = 0;
    if (empty.Elements.Max)
        ResizeSetElements(&empty, 0);
    empty.FirstFreeIndex = -1;
    empty.NumFreeIndices = 0;
    empty.Flags.NumBits = 0;
    if (empty.Flags.MaxBits)
    {
        empty.Flags.MaxBits = 0;
        ResizeBitArray(&empty.Flags, 0);
    }
    if (empty.Flags.SecondaryData)
        FMemoryFree(empty.Flags.SecondaryData);
    if (empty.Elements.Data)
        FMemoryFree(empty.Elements.Data);
}

static __forceinline void ResetSet(void* setPtr)
{
    FSetLayout& dst = *reinterpret_cast<FSetLayout*>(setPtr);
    FSetLayout empty;
    empty.Elements.Data = nullptr;
    empty.Elements.Num = 0;
    Unknown_14045dca0(&empty.Flags, false, 0);
    empty.FirstFreeIndex = -1;
    empty.NumFreeIndices = 0;
    empty.SecondaryHash = nullptr;
    empty.HashSize = 0;
    if (&dst != &empty)
    {
        sub_140467110(&dst, &empty);
        MoveHash(dst, empty);
    }
    empty.HashSize = 0;
    EmptySetElements(&empty, 0);
    if (empty.Flags.SecondaryData)
        FMemoryFree(empty.Flags.SecondaryData);
    if (empty.Elements.Data)
        FMemoryFree(empty.Elements.Data);
}

ASubstancesAndEffects* ASubstancesAndEffects_Constructor(ASubstancesAndEffects* self)
{
    Unknown_141174200(self);
    *reinterpret_cast<uint64**>(self) = &VTable_141fa6670;

    self->BPT_HealthObject.Class = nullptr;
    self->HealthObject = nullptr;
    InitSet(*reinterpret_cast<FSetLayout*>(self->StdEffectsList_raw));
    self->AutoSubstancesSearch = true;
    InitSet(*reinterpret_cast<FSetLayout*>(self->ActiveEffects_raw));
    self->AutoTriggeredEffectsSearch = true;

    self->BPT_THC.Class = nullptr;
    self->BD_THC = nullptr;
    InitSet(*reinterpret_cast<FSetLayout*>(self->TDES_THC_raw));
    self->BPT_THCSativa.Class = nullptr;
    self->BD_THCSativa = nullptr;
    InitSet(*reinterpret_cast<FSetLayout*>(self->TDES_THCSativa_raw));
    self->BPT_Amfetamina.Class = nullptr;
    self->BD_Amfetamina = nullptr;
    InitSet(*reinterpret_cast<FSetLayout*>(self->TDES_Amfetamina_raw));
    self->BPT_Metaamfetamina.Class = nullptr;
    self->BD_Metaamfetamina = nullptr;
    InitSet(*reinterpret_cast<FSetLayout*>(self->TDES_Metaamfetamina_raw));
    self->BPT_MDMA.Class = nullptr;
    self->BD_MDMA = nullptr;
    InitSet(*reinterpret_cast<FSetLayout*>(self->TDES_MDMA_raw));
    self->BPT_Ergolina.Class = nullptr;
    self->BD_Ergolina = nullptr;
    InitSet(*reinterpret_cast<FSetLayout*>(self->TDES_Ergolina_raw));
    self->BPT_Tryptamina.Class = nullptr;
    self->BD_Tryptamina = nullptr;
    InitSet(*reinterpret_cast<FSetLayout*>(self->TDES_Tryptamina_raw));
    self->BPT_Psylocybina.Class = nullptr;
    self->BD_Psylocybina = nullptr;
    InitSet(*reinterpret_cast<FSetLayout*>(self->TDES_Psylocybina_raw));
    self->BPT_Alkaloid.Class = nullptr;
    self->BD_Alkaloid = nullptr;
    InitSet(*reinterpret_cast<FSetLayout*>(self->TDES_Alkaloid_raw));
    self->BPT_Diamorfina.Class = nullptr;
    self->BD_Diamorfina = nullptr;
    InitSet(*reinterpret_cast<FSetLayout*>(self->TDES_Diamorfina_raw));
    self->BPT_Piperydyna.Class = nullptr;
    self->BD_Piperydyna = nullptr;
    InitSet(*reinterpret_cast<FSetLayout*>(self->TDES_Piperydyna_raw));

    reinterpret_cast<uint8*>(self)[0x34] |= 2;
    self->tempSubsBeingAbs = false;
    self->MajorVersion = 1;
    self->SubVersion = 1;
    self->MaxSubstances = 11;

    {
        FName name;
        FNameConstruct(&name, L"Factor Defaults", 1);
        void* cls = sub_1404a6220();
        self->FactorDefaults = reinterpret_cast<USDB_BodyHealthComp*>(
            ConstructSubobject(self, *(uint64*)&name, cls, cls, true, false, false));
    }
    {
        FName name;
        FNameConstruct(&name, L"Factor MinClamp", 1);
        void* cls = sub_1404a6220();
        self->MinValues = reinterpret_cast<USDB_BodyHealthComp*>(
            ConstructSubobject(self, *(uint64*)&name, cls, cls, true, false, false));
    }
    {
        FName name;
        FNameConstruct(&name, L"Factor MaxClamp", 1);
        void* cls = sub_1404a6220();
        self->MaxValues = reinterpret_cast<USDB_BodyHealthComp*>(
            ConstructSubobject(self, *(uint64*)&name, cls, cls, true, false, false));
    }

    USDB_BodyHealthComp_InitBucketAsFactors(self->FactorDefaults);
    USDB_BodyHealthComp_InitBucketAsMinClamp((Unknown_14047c040Class*)self->MinValues);
    self->MaxValues->InitBucketAsMinClamp();

    self->selfTimer = 0.0f;

    ResetSet16(self->TDES_THC_raw);
    ResetSet16(self->TDES_THCSativa_raw);
    ResetSet16(self->TDES_Amfetamina_raw);
    ResetSet16(self->TDES_Metaamfetamina_raw);
    ResetSet16(self->TDES_MDMA_raw);
    ResetSet16(self->TDES_Ergolina_raw);
    ResetSet(self->TDES_Tryptamina_raw);
    ResetSet(self->TDES_Psylocybina_raw);
    ResetSet(self->TDES_Alkaloid_raw);
    ResetSet(self->TDES_Diamorfina_raw);
    ResetSet(self->TDES_Piperydyna_raw);

    {
        FSetLayout empty;
        empty.Elements.Data = nullptr;
        empty.Elements.Num = 0;
        Unknown_14045dca0(&empty.Flags, false, 0);
        empty.FirstFreeIndex = -1;
        empty.SecondaryHash = nullptr;
        empty.NumFreeIndices = 0;
        empty.HashSize = 0;
        Unknown_140466f20(self->StdEffectsList_raw, &empty);
        empty.HashSize = 0;
        EmptySetElements(&empty, 0);
        if (empty.Flags.SecondaryData)
            FMemoryFree(empty.Flags.SecondaryData);
        if (empty.Elements.Data)
            FMemoryFree(empty.Elements.Data);
    }

    return self;
}
