// address: 0x1404807f0
// name: ASubstancesAndEffects::MergeWithWorld
// attempt: 271 of 8024 bytes right, 107 of 2063 instructions match
// uses: Unknown_140465bc0::Unknown_140465bc0_Release = 0x140465bc0
// uses: Unknown_PointerMap::Unknown_140475070 = 0x140475070
// uses: Unknown_14045a650 = 0x14045a650
// uses: Unknown_141766e40 = 0x141766e40
// uses: FMemoryFree = 0x1404ec100
// uses: ZeroVector = 0x142ddaac0
// uses: sub_1404a26f0 = 0x1404a26f0
// uses: sub_1404acb20 = 0x1404acb20
// uses: sub_14049a7f0 = 0x14049a7f0
// uses: sub_14049a8b0 = 0x14049a8b0
// uses: sub_140499dd0 = 0x140499dd0
// uses: sub_14049a0d0 = 0x14049a0d0
// uses: sub_14049a010 = 0x14049a010
// uses: sub_140499f50 = 0x140499f50
// uses: sub_14049a970 = 0x14049a970
// uses: sub_14049a2f0 = 0x14049a2f0
// uses: sub_140499d10 = 0x140499d10
// uses: sub_140499e90 = 0x140499e90
// uses: sub_14049a190 = 0x14049a190
// uses: sub_14049b2f0 = 0x14049b2f0
// uses: sub_141444250 = 0x141444250
// uses: sub_14045dc10 = 0x14045dc10
// uses: sub_1402e0ad0 = 0x1402e0ad0
// uses: sub_1402e14f0 = 0x1402e14f0
// uses: sub_14045d300 = 0x14045d300
// uses: sub_14045cfe0 = 0x14045cfe0
// uses: sub_14045d030 = 0x14045d030
// uses: sub_14045d080 = 0x14045d080
// uses: sub_14045d0d0 = 0x14045d0d0
// uses: sub_14045d120 = 0x14045d120
// uses: sub_14045d170 = 0x14045d170
// uses: sub_14045d1c0 = 0x14045d1c0
// uses: sub_14045d210 = 0x14045d210
// uses: sub_14045d260 = 0x14045d260
// uses: sub_141752890 = 0x141752890
// uses: sub_1405533d0 = 0x1405533d0
#include "types/ASubstancesAndEffects.h"
#include "types/ATriggeredDrugEffect.h"

struct FDelegateHandle { uint64 ID; };

struct Unknown_140465bc0
{
    void* object;
    void* first;
    uint8 unknown_10[0x20];
    void* second;
    uint8 unknown_38[0x10];
    FDelegateHandle value;
    bool active;
    void Unknown_140465bc0_Release();
};

struct FActorIterator
{
    int32 Flags;
    uint8 Pad04[4];
    void* World;
    void** ObjectArray;
    int32 ObjectArrayNum;
    int32 Pad2C;
    int32 Index;
    bool bReachedEnd;
    uint8 Pad35[3];
    int32 Consumed;
    uint8 Pad3C[4];
    void* CurrentObject;
    void** DynamicArray;
    int32 DynamicArrayNum;
    uint8 Pad54[12];
    FDelegateHandle Handle;
    bool bActive;
    uint8 Pad69[7];
};

struct Unknown_PointerMap
{
    uint8 Data[0x50];
    int32* Unknown_140475070(int32* outId, void* const& key);
};

struct FActorSpawnParameters
{
    uint8 Data[0x38];
};

void Unknown_14045a650(void* set, int32* outId, void* const* elem, bool* alreadyPresent);
void Unknown_141766e40(void* object, FDelegateHandle value);
void FMemoryFree(void* memory);
extern "C" FVector ZeroVector;

void* sub_1404a26f0();
void* sub_1404acb20();
void* sub_14049a7f0();
void* sub_14049a8b0();
void* sub_140499dd0();
void* sub_14049a0d0();
void* sub_14049a010();
void* sub_140499f50();
void* sub_14049a970();
void* sub_14049a2f0();
void* sub_140499d10();
void* sub_140499e90();
void* sub_14049a190();
void* sub_14049b2f0();

void* sub_141444250(UWorld* world, void* cls, const FVector* loc, const FRotator* rot, const FActorSpawnParameters* params);
void sub_14045dc10(void* iter, void* world, void* cls, int32 flags);
void sub_1402e0ad0(void* iter, void* world, void* cls);
void sub_1402e14f0(void* iter);
bool sub_14045d300(void* obj);
bool sub_14045cfe0(void* obj);
bool sub_14045d030(void* obj);
bool sub_14045d080(void* obj);
bool sub_14045d0d0(void* obj);
bool sub_14045d120(void* obj);
bool sub_14045d170(void* obj);
bool sub_14045d1c0(void* obj);
bool sub_14045d210(void* obj);
bool sub_14045d260(void* obj);
void sub_141752890(FActorSpawnParameters* params);
FRotator* sub_1405533d0(void* quat, FRotator* outRot);

static inline bool IsChildOf(void* cls, void* baseCls)
{
    uint8* cur = static_cast<uint8*>(cls);
    while (cur)
    {
        if (cur == baseCls)
            return true;
        cur = *reinterpret_cast<uint8**>(cur + 0x30);
    }
    return false;
}

static inline bool IsA_Class(void* obj, void* cls)
{
    if (!obj)
        return false;
    uint8* objCls = *reinterpret_cast<uint8**>(static_cast<uint8*>(obj) + 0x10);
    uint8* target = static_cast<uint8*>(cls) + 0x88;
    int32 idx = *reinterpret_cast<int32*>(target + 8);
    if (idx <= *reinterpret_cast<int32*>(objCls + 0x90))
    {
        uint8** tree = *reinterpret_cast<uint8***>(objCls + 0x88);
        return tree[idx] == target;
    }
    return false;
}

static inline void FindOrSpawnSubstance(
    UWorld* world,
    AActiveSubstance*& slot,
    void* bpClass,
    void* targetClass,
    bool (*isAFn)(void*),
    const FVector& loc,
    const FRotator& rot,
    const FActorSpawnParameters& params)
{
    if (!slot)
    {
        FActorIterator it;
        sub_14045dc10(&it, world, targetClass, 0);
        while (!it.bReachedEnd)
        {
            void* obj = it.CurrentObject;
            if (!obj || !isAFn(obj))
                obj = nullptr;
            slot = static_cast<AActiveSubstance*>(obj);
            sub_1402e14f0(&it);
        }
        reinterpret_cast<Unknown_140465bc0*>(&it.World)->Unknown_140465bc0_Release();
    }
    if (!slot)
    {
        void* spawnCls = (bpClass && IsChildOf(bpClass, sub_14049b2f0())) ? bpClass : nullptr;
        void* spawned = sub_141444250(world, spawnCls, &loc, &rot, &params);
        if (!spawned || !isAFn(spawned))
            spawned = nullptr;
        slot = static_cast<AActiveSubstance*>(spawned);
    }
}

void ASubstancesAndEffects::MergeWithWorld(class UWorld*& world)
{
    FActorSpawnParameters params;
    sub_141752890(&params);

    FVector loc = ZeroVector;
    FRotator rot = { 0.0f, 0.0f, 0.0f };
    uint8* root = *reinterpret_cast<uint8**>(reinterpret_cast<uint8*>(this) + 0x158);
    if (root)
    {
        loc = *reinterpret_cast<FVector*>(root + 0x190);
        float* cachedQuat = reinterpret_cast<float*>(root + 0x1c0);
        float* curQuat = reinterpret_cast<float*>(root + 0x180);
        if (curQuat[0] != cachedQuat[0] || curQuat[1] != cachedQuat[1] || curQuat[2] != cachedQuat[2] || curQuat[3] != cachedQuat[3])
        {
            cachedQuat[0] = curQuat[0];
            cachedQuat[1] = curQuat[1];
            cachedQuat[2] = curQuat[2];
            cachedQuat[3] = curQuat[3];
            FRotator tmp;
            *reinterpret_cast<FRotator*>(root + 0x1d0) = *sub_1405533d0(curQuat, &tmp);
        }
        rot = *reinterpret_cast<FRotator*>(root + 0x1d0);
    }

    // 1. HealthObject
    {
        FActorIterator it;
        sub_14045dc10(&it, world, sub_1404a26f0(), 0);
        while (!it.bReachedEnd)
        {
            void* obj = it.CurrentObject;
            if (obj && sub_14045d300(obj) && obj != HealthObject)
                HealthObject = static_cast<AHumanoidActor*>(obj);
            sub_1402e14f0(&it);
        }
        reinterpret_cast<Unknown_140465bc0*>(&it.World)->Unknown_140465bc0_Release();
    }
    if (!HealthObject)
    {
        void* bp = *reinterpret_cast<void**>(&BPT_HealthObject);
        void* baseCls = sub_1404a26f0();
        void* spawnCls = (bp && IsChildOf(bp, baseCls)) ? bp : baseCls;
        void* spawned = sub_141444250(world, spawnCls, &loc, &rot, &params);
        if (!spawned || !sub_14045d300(spawned))
            spawned = nullptr;
        HealthObject = static_cast<AHumanoidActor*>(spawned);
    }

    // 2. 11 ActiveSubstances
    FindOrSpawnSubstance(world, BD_THC, *reinterpret_cast<void**>(&BPT_THC), sub_14049a7f0(), sub_14045d210, loc, rot, params);
    FindOrSpawnSubstance(world, BD_THCSativa, *reinterpret_cast<void**>(&BPT_THCSativa), sub_14049a8b0(), sub_14045d210, loc, rot, params);
    FindOrSpawnSubstance(world, BD_Amfetamina, *reinterpret_cast<void**>(&BPT_Amfetamina), sub_140499dd0(), sub_14045d030, loc, rot, params);
    FindOrSpawnSubstance(world, BD_Metaamfetamina, *reinterpret_cast<void**>(&BPT_Metaamfetamina), sub_14049a0d0(), sub_14045d120, loc, rot, params);
    FindOrSpawnSubstance(world, BD_MDMA, *reinterpret_cast<void**>(&BPT_MDMA), sub_14049a010(), sub_14045d0d0, loc, rot, params);
    FindOrSpawnSubstance(world, BD_Ergolina, *reinterpret_cast<void**>(&BPT_Ergolina), sub_140499f50(), sub_14045d080, loc, rot, params);
    FindOrSpawnSubstance(world, BD_Tryptamina, *reinterpret_cast<void**>(&BPT_Tryptamina), sub_14049a970(), sub_14045d260, loc, rot, params);
    FindOrSpawnSubstance(world, BD_Psylocybina, *reinterpret_cast<void**>(&BPT_Psylocybina), sub_14049a2f0(), sub_14045d170, loc, rot, params);
    FindOrSpawnSubstance(world, BD_Alkaloid, *reinterpret_cast<void**>(&BPT_Alkaloid), sub_140499d10(), sub_14045cfe0, loc, rot, params);
    FindOrSpawnSubstance(world, BD_Diamorfina, *reinterpret_cast<void**>(&BPT_Diamorfina), sub_140499e90(), sub_14045d030, loc, rot, params);
    FindOrSpawnSubstance(world, BD_Piperydyna, *reinterpret_cast<void**>(&BPT_Piperydyna), sub_14049a190(), sub_14045d1c0, loc, rot, params);

    // 3. ATriggeredDrugEffect actors
    FActorIterator it;
    it.Flags = 0;
    it.bActive = false;
    sub_1402e0ad0(&it.World, world, sub_1404acb20());
    it.bActive = true;
    sub_1402e14f0(&it);
    while (!it.bReachedEnd)
    {
        void* obj = it.CurrentObject;
        if (!IsA_Class(obj, sub_1404acb20()))
            obj = nullptr;
        ATriggeredDrugEffect* effect = static_cast<ATriggeredDrugEffect*>(obj);
        effect->HealthObject = HealthObject;

        int32 id = -1;
        bool alreadyIn = false;
        alreadyIn |= (*reinterpret_cast<Unknown_PointerMap*>(TDES_THC_raw)->Unknown_140475070(&id, effect) != -1);
        alreadyIn |= (*reinterpret_cast<Unknown_PointerMap*>(TDES_THCSativa_raw)->Unknown_140475070(&id, effect) != -1);
        alreadyIn |= (*reinterpret_cast<Unknown_PointerMap*>(TDES_Amfetamina_raw)->Unknown_140475070(&id, effect) != -1);
        alreadyIn |= (*reinterpret_cast<Unknown_PointerMap*>(TDES_Metaamfetamina_raw)->Unknown_140475070(&id, effect) != -1);
        alreadyIn |= (*reinterpret_cast<Unknown_PointerMap*>(TDES_MDMA_raw)->Unknown_140475070(&id, effect) != -1);
        alreadyIn |= (*reinterpret_cast<Unknown_PointerMap*>(TDES_Ergolina_raw)->Unknown_140475070(&id, effect) != -1);
        alreadyIn |= (*reinterpret_cast<Unknown_PointerMap*>(TDES_Tryptamina_raw)->Unknown_140475070(&id, effect) != -1);
        alreadyIn |= (*reinterpret_cast<Unknown_PointerMap*>(TDES_Psylocybina_raw)->Unknown_140475070(&id, effect) != -1);
        alreadyIn |= (*reinterpret_cast<Unknown_PointerMap*>(TDES_Alkaloid_raw)->Unknown_140475070(&id, effect) != -1);
        alreadyIn |= (*reinterpret_cast<Unknown_PointerMap*>(TDES_Diamorfina_raw)->Unknown_140475070(&id, effect) != -1);
        alreadyIn |= (*reinterpret_cast<Unknown_PointerMap*>(TDES_Piperydyna_raw)->Unknown_140475070(&id, effect) != -1);

        if (!alreadyIn)
        {
            int32 outId = 0;
            void* elem = effect;
            switch (effect->substanceIndex)
            {
            case 1: Unknown_14045a650(TDES_THC_raw, &outId, &elem, nullptr); break;
            case 2: Unknown_14045a650(TDES_THCSativa_raw, &outId, &elem, nullptr); break;
            case 3: Unknown_14045a650(TDES_Amfetamina_raw, &outId, &elem, nullptr); break;
            case 4: Unknown_14045a650(TDES_Metaamfetamina_raw, &outId, &elem, nullptr); break;
            case 5: Unknown_14045a650(TDES_MDMA_raw, &outId, &elem, nullptr); break;
            case 6: Unknown_14045a650(TDES_Ergolina_raw, &outId, &elem, nullptr); break;
            case 7: Unknown_14045a650(TDES_Tryptamina_raw, &outId, &elem, nullptr); break;
            case 8: Unknown_14045a650(TDES_Psylocybina_raw, &outId, &elem, nullptr); break;
            case 9: Unknown_14045a650(TDES_Alkaloid_raw, &outId, &elem, nullptr); break;
            case 10: Unknown_14045a650(TDES_Diamorfina_raw, &outId, &elem, nullptr); break;
            case 11: Unknown_14045a650(TDES_Piperydyna_raw, &outId, &elem, nullptr); break;
            default: Unknown_14045a650(StdEffectsList_raw, &outId, &elem, nullptr); break;
            }
        }
        sub_1402e14f0(&it);
    }
    if (it.bActive)
    {
        it.bActive = false;
        Unknown_141766e40(it.World, it.Handle);
        if (it.DynamicArray)
            FMemoryFree(it.DynamicArray);
        if (it.ObjectArray)
            FMemoryFree(it.ObjectArray);
    }
}
