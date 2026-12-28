// address: 0x140462260
// name: Unknown_140462260
// uses: ResizeBitArray = 0x140245dd0
// uses: ResizeSetElements = 0x140246e60
// uses: sub_140467110 = 0x140467110
// uses: EB_BodyHealth_StaticClass = 0x1404a14e0
// uses: EB_BrainFuncs_StaticClass = 0x1404a1720
// uses: EB_Perception_StaticClass = 0x1404a1960
// uses: EB_Physical_StaticClass = 0x1404a1d80
// uses: EB_Spirit_StaticClass = 0x1404a23e0
// uses: FMemoryFree = 0x1404ec100
// uses: FNameConstruct = 0x1405b4190
// uses: ConstructSubobject = 0x1406ff620
// uses: Unknown_141174200 = 0x141174200
// uses: Unknown_141fa6ea0 = 0x141fa6ea0
#include "types/ATriggeredDrugEffect.h"
#include "types/UEB_BodyHealth.h"
#include "types/UEB_Spirit.h"
#include "types/UEB_Perception.h"
#include "types/UEB_BrainFunctions.h"
#include "types/UEB_Physical.h"

void Unknown_141174200(void* self);
void Unknown_141fa6ea0(void);
FName* FNameConstruct(FName* outName, const wchar_t* name, int32 findType);
void* EB_BodyHealth_StaticClass();
void* EB_Spirit_StaticClass();
void* EB_Perception_StaticClass();
void* EB_BrainFuncs_StaticClass();
void* EB_Physical_StaticClass();
void* ConstructSubobject(void* outer, uint64 name, void* clsA, void* clsB, bool a, bool b, bool c);
void FMemoryFree(void* ptr);

struct FSetBits
{
    uint32 Inline[4];
    uint32* Secondary;
    int32 NumBits;
    int32 MaxBits;
};

struct Unknown_140466f20_Allocator
{
    int32 inlineValue;
    void* heapData;
};

struct FSparseElements
{
    TArray<void> Elements;
    FSetBits Flags;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
};

struct Unknown_140466f20_Struct
{
    FSparseElements Sparse;
    Unknown_140466f20_Allocator allocator;
    int32 HashSize;
};

FSparseElements& sub_140467110(FSparseElements& to, FSparseElements& from);
void ResizeSetElements(void* elements, int32 prevNum);
void ResizeBitArray(FSetBits* bits, int32 prevMax);

static inline void MoveAllocator(Unknown_140466f20_Allocator& to, Unknown_140466f20_Allocator& from)
{
    void* data = from.heapData;
    if (!data)
        to.inlineValue = from.inlineValue;
    if (to.heapData)
        FMemoryFree(to.heapData);
    to.heapData = data;
    from.heapData = nullptr;
}

static inline void InitStorageFirst(FSparseElements& set)
{
    auto& elements = set.Elements;
    elements.Data = nullptr;
    elements.Num = 0;
    elements.Max = 0;
    auto& flags = set.Flags;
    flags.Secondary = nullptr;
    flags.NumBits = 0;
    flags.MaxBits = 0;
}

static inline void InitStorage(FSparseElements& set)
{
    InitStorageFirst(set);
    set.FirstFreeIndex = -1;
    set.NumFreeIndices = 0;
}

static inline void InitSet(Unknown_140466f20_Struct& set)
{
    InitStorage(set.Sparse);
    set.allocator.heapData = nullptr;
    set.HashSize = 0;
}

static inline void ResetSet(Unknown_140466f20_Struct& set)
{
    Unknown_140466f20_Struct empty;
    InitSet(empty);
    if (&set != &empty)
    {
        sub_140467110(set.Sparse, empty.Sparse);
        MoveAllocator(set.allocator, empty.allocator);
        set.HashSize = empty.HashSize;
    }
    empty.HashSize = 0;
    auto& sparse = empty.Sparse;
    sparse.Elements.Num = 0;
    if (sparse.Elements.Max)
        ResizeSetElements(&sparse, 0);
    sparse.FirstFreeIndex = -1;
    sparse.NumFreeIndices = 0;
    sparse.Flags.NumBits = 0;
    if (sparse.Flags.MaxBits)
    {
        sparse.Flags.MaxBits = 0;
        ResizeBitArray(&sparse.Flags, 0);
    }
    if (sparse.Flags.Secondary)
        FMemoryFree(sparse.Flags.Secondary);
    if (sparse.Elements.Data)
        FMemoryFree(sparse.Elements.Data);
}

static inline uint64 TriggerName(FName& tmp, const wchar_t* text)
{
    // ConstructSubobject takes the two FName fields in a single register.
    return *(uint64*)FNameConstruct(&tmp, text, 1);
}

static inline void ClearSlots(ATriggeredDrugEffect* effect)
{
    ((uint64*)effect->unknown_3c0)[0] = 0;
    ((uint64*)effect->unknown_3c0)[1] = 0;
    ((uint64*)effect->unknown_3c0)[2] = 0;
    ((uint64*)effect->unknown_3c0)[3] = 0;
    ((uint64*)effect->unknown_3c0)[4] = 0;
}

// Stores through raw storage stay where they are written; the compiler moves
// the same stores when they go through the typed fields (see 140461fd0).
template <class T>
static inline T& At(void* self, int32 offset) { return *(T*)((uint8*)self + offset); }

// The eleven derived constructors and all five trigger component slots identify the base.
void* Unknown_140462260(void* obj)
{
    auto* effect = static_cast<ATriggeredDrugEffect*>(obj);
    Unknown_141174200(obj);
    // The AActor prefix (vtable and tick flags) is opaque in the generated header.
    *(void**)effect = (void*)&Unknown_141fa6ea0;
    effect->hasTriggered = false;
    effect->ListAssociated = false;
    effect->substanceIndex = 0;
    effect->TakeTriggered = false;
    effect->AddictionTriggered = false;
    effect->ToleranceTriggered = false;
    effect->substanceIndexTriggering = 0;
    effect->liveEffect = false;
    effect->TimeToLive = 0;
    effect->continousEffect = false;
    effect->cooldownTime = 0.1f;
    effect->isNPCEffect = false;
    effect->bp_InnerIndex = 0;
    auto& blockList = *(Unknown_140466f20_Struct*)effect->StartBlockList_raw;
    InitStorageFirst(blockList.Sparse);
    At<int32>(&blockList.Sparse.FirstFreeIndex, 0) = -1;
    At<int32>(&blockList.Sparse.NumFreeIndices, 0) = 0;
    At<void*>(&blockList.allocator.heapData, 0) = nullptr;
    At<int32>(&blockList.HashSize, 0) = 0;
    // StartCount and LastTriggeredTime are both zero: one qword store in the game.
    At<uint64>(&effect->StartCount, 0) = 0;
    effect->LastTriggeredEndTime = 0;
    effect->isWorking = false;
    // The private fields between rootHandler and ETA have no reflected names.
    ClearSlots(effect);
    effect->ETA_IsTriggering = false;
    effect->ETA_CanTriggerAlone = false;
    effect->ETA_CheckAsEqualAndLess = false;
    effect->ETA_ActivateValue = 0.5f;
    effect->ETT_IsTriggering = false;
    effect->ETT_CanTriggerAlone = false;
    effect->ETT_CheckAsEqualAndLess = false;
    effect->ETT_ActivateValue = 0.35f;
    effect->HB_IsTriggering = false;
    effect->HB_CanTriggerAlone = false;
    effect->HB_ActivateWhenAll = true;
    effect->HB_CheckAsEqualAndLess = true;
    effect->HBC_nervousSystem = false;
    effect->HBC_digestiveSystem = false;
    effect->HBC_urinaryTract = false;
    effect->HBC_liver = false;
    effect->HBC_kidneys = false;
    effect->HBC_circulatory = false;
    effect->HBC_respiratory = false;
    effect->HBC_heart = false;
    At<void*>(&effect->BodyHealthTriggerValues, 0) = nullptr;
    effect->Spirit_IsTriggering = false;
    effect->Spirit_CanTriggerAlone = false;
    effect->Spirit_ActivateWhenAll = true;
    effect->Spirit_CheckAsEqualAndLess = true;
    effect->SC_Afraid = false;
    effect->SC_Agrresive = false;
    effect->SC_Sad = false;
    effect->SC_Happy = false;
    effect->SC_Calm = false;
    effect->SC_Enraged = false;
    At<void*>(&effect->SpiritTriggerValues, 0) = nullptr;
    effect->Per_IsTriggering = false;
    effect->Per_CanTriggerAlone = false;
    effect->Per_ActivateWhenAll = false;
    effect->Per_CheckAsEqualAndLess = false;
    effect->PRC_SoundHal = false;
    effect->PRC_VoiceHal = false;
    effect->PRC_Scotomas = false;
    effect->PRC_ColorTrans = false;
    effect->PRC_SizeTrans = false;
    effect->PRC_Contours = false;
    effect->PRC_ImgCreation = false;
    effect->PRC_SelfHearthHear = false;
    effect->PRC_TimeMultiplier = false;
    effect->PRC_FOVMultiplier = false;
    effect->PRC_THC = false;
    effect->PRC_THCSativa = false;
    effect->PRC_Amfetamina = false;
    effect->PRC_Metaamfetamina = false;
    effect->PRC_MDMA = false;
    effect->PRC_Ergolina = false;
    effect->PRC_Tryptamina = false;
    effect->PRC_Psylocybina = false;
    effect->PRC_Alkaloid = false;
    effect->PRC_Diamorfina = false;
    effect->PRC_Piperydyna = false;
    At<void*>(&effect->PerceptionTriggerValues, 0) = nullptr;
    effect->BFuncs_IsTriggering = false;
    effect->BFuncs_CanTriggerAlone = false;
    effect->BFuncs_ActivateWhenAll = true;
    effect->BFuncs_CheckAsEqualAndLess = true;
    effect->BFC_Mathematics = false;
    effect->BFC_Navigation = false;
    effect->BFC_Observation = false;
    effect->BFC_Communication = false;
    At<void*>(&effect->BrainFuncsTriggerValues, 0) = nullptr;
    effect->Phys_IsTriggering = false;
    effect->Phys_CanTriggerAlone = false;
    effect->Phys_ActivateWhenAll = true;
    effect->Phys_CheckAsEqualAndLess = true;
    effect->PHC_MovementSpeed = false;
    effect->PHC_StaminaMultiplier = false;
    effect->PHC_MovementCoordination = false;
    effect->PHC_IrisDisfunction = false;
    effect->PHC_Seizures = false;
    At<void*>(&effect->PhysicalTriggerValues, 0) = nullptr;
    effect->tickTime = 0;
    effect->framesPassed = 0;
    effect->nonCalcFramesCount = 0;
    effect->framesOffset = 0;
    effect->minCalcFramesSkip = 10;
    effect->minTimeSkip = 0.3f;
    effect->EffectStartInnerTime = 0;
    effect->EffectEndInnerTime = 0;
    effect->InnerEffectTimer = 0;
    effect->EffectStartRootTime = 0;
    effect->EffectEndRootTime = 0;
    effect->DrugSessionRun = false;
    effect->HealthObject = nullptr;
    effect->unknown_000[0x34] &= 0xfd;

    FName tmp;
    uint64 name = TriggerName(tmp, L"DBH_TriggersValues");
    void* cls = EB_BodyHealth_StaticClass();
    effect->BodyHealthTriggerValues = (UEB_BodyHealth*)ConstructSubobject(obj, name, cls, cls, true, false, false);
    name = TriggerName(tmp, L"DS_TriggersValues");
    cls = EB_Spirit_StaticClass();
    effect->SpiritTriggerValues = (UEB_Spirit*)ConstructSubobject(obj, name, cls, cls, true, false, false);
    name = TriggerName(tmp, L"DPR_TriggersValues");
    cls = EB_Perception_StaticClass();
    effect->PerceptionTriggerValues = (UEB_Perception*)ConstructSubobject(obj, name, cls, cls, true, false, false);
    name = TriggerName(tmp, L"DBF_TriggersValues");
    cls = EB_BrainFuncs_StaticClass();
    effect->BrainFuncsTriggerValues = (UEB_BrainFunctions*)ConstructSubobject(obj, name, cls, cls, true, false, false);
    name = TriggerName(tmp, L"DPH_TriggersValues");
    cls = EB_Physical_StaticClass();
    effect->PhysicalTriggerValues = (UEB_Physical*)ConstructSubobject(obj, name, cls, cls, true, false, false);

    auto& health = *effect->BodyHealthTriggerValues;
    health.nervousSystem = 1;
    health.digestiveSystem = 1;
    health.urinaryTract = 1;
    health.liver = 1;
    health.kidneys = 1;
    health.circulatory = 1;
    health.respiratory = 1;
    health.heart = 1;
    auto& spirit = *effect->SpiritTriggerValues;
    spirit.Afraid = 0;
    spirit.Agrresive = 0;
    spirit.Sad = 0;
    spirit.Happy = 0;
    spirit.Calm = 0;
    spirit.Enraged = 0;
    auto& perception = *effect->PerceptionTriggerValues;
    perception.soundHal = 0;
    perception.VoiceHal = 0;
    perception.Scotomas = 0;
    perception.ColorTrans = 0;
    perception.SizeTrans = 0;
    perception.Contours = 0;
    perception.ImgCreation = 0;
    perception.SelfHearthHear = 0;
    perception.TimeMultiplier = 1;
    perception.FOVMultiplier = 1;
    perception.THC = 0;
    perception.THCSativa = 0;
    perception.Amfetamina = 0;
    perception.Metaamfetamina = 0;
    perception.MDMA = 0;
    perception.Ergolina = 0;
    perception.Tryptamina = 0;
    perception.Psylocybina = 0;
    perception.Alkaloid = 0;
    perception.Diamorfina = 0;
    perception.Piperydyna = 0;
    auto& brain = *effect->BrainFuncsTriggerValues;
    brain.Mathematics = 0;
    brain.Navigation = 0;
    brain.Observation = 0;
    brain.Communication = 0;
    auto& physical = *effect->PhysicalTriggerValues;
    physical.MovementSpeed = 1;
    physical.staminaMultiplier = 1;
    physical.MovementCoordination = 0;
    physical.IrisDisfunction = 0;
    physical.Seizures = 0;

    ResetSet(blockList);
    float lastTriggeredEndTime = -1.1f * effect->cooldownTime;
    effect->hasTriggered = false;
    effect->LastTriggeredTime = 0;
    effect->isWorking = false;
    effect->LastTriggeredEndTime = lastTriggeredEndTime;
    effect->TakeTriggered = false;
    effect->AddictionTriggered = false;
    effect->ToleranceTriggered = false;
    effect->substanceIndexTriggering = 0;
    effect->DrugSessionRun = false;
    effect->tickTime = 0;
    effect->framesPassed = 0;
    effect->nonCalcFramesCount = 0;
    effect->framesOffset = 0;
    effect->EffectStartInnerTime = 0;
    effect->EffectEndInnerTime = 0;
    effect->EffectStartRootTime = 0;
    effect->EffectEndRootTime = 0;
    return obj;
}
