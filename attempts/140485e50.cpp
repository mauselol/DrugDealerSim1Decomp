// address: 0x140485e50
// name: UNextSingleton::ReasearchForStaticMeshes
// attempt: 231 of 4952 bytes right, 271 of 1234 instructions match
// uses: UNextSingleton::InitSystemsActors = 0x14047c7a0
// uses: ABU_UpgradeLineActor::RefreshDetailsAfterLoad = 0x140488600
// uses: ATS_Manager::CalcNextIndexBasedOnIndex = 0x14046d150
// uses: ATS_Manager::RegisterOnLoadTunnel = 0x140488770
// uses: ATS_Manager::ValidateIndex = 0x1404940c0
// uses: Unknown_140465bc0::Unknown_140465bc0_Release = 0x140465bc0
// uses: Unknown_140468960Class::Unknown_140468960 = 0x140468960
// uses: Unknown_1402ff420 = 0x1402ff420
// uses: Unknown_141766e40 = 0x141766e40
// uses: ResetNextSingletonGlobal = 0x14048f110
// uses: sub_1404748d0 = 0x1404748d0
// uses: FreeStringIntMap = 0x14029e4d0
// uses: FNameToString = 0x1405cb260
// uses: FStringResize = 0x140246870
// uses: StrihashDeprecated = 0x14023a210
// uses: FCString_Stricmp = 0x1402e0990
// uses: FindFirstSetBit = 0x14023f060
// uses: FMemory_Malloc = 0x1404f6660
// uses: FMemoryFree = 0x1404ec100
// uses: FMemoryMove = 0x141e3e34a
// uses: sub_14049dfd0 = 0x14049dfd0
// uses: sub_1404afb70 = 0x1404afb70
// uses: sub_1404abc60 = 0x1404abc60
// uses: sub_140466f80 = 0x140466f80
// uses: sub_14047e8d0 = 0x14047e8d0
// uses: sub_140471140 = 0x140471140
// uses: sub_140471b30 = 0x140471b30
// uses: Unknown_14189e9c0 = 0x14189e9c0
// uses: Unknown_141774da0 = 0x141774da0
// uses: Unknown_1402e0ad0 = 0x1402e0ad0
// uses: Unknown_1402e14f0 = 0x1402e14f0
// uses: Unknown_1405b20f0 = 0x1405b20f0
// uses: Unknown_14045dc10 = 0x14045dc10
// uses: Unknown_14045d2b0 = 0x14045d2b0
// uses: Unknown_14045d350 = 0x14045d350
// uses: Unknown_14045dca0 = 0x14045dca0
// uses: Unknown_14045c370 = 0x14045c370
// uses: Unknown_1402396a0 = 0x1402396a0
// uses: Unknown_141187090 = 0x141187090
// uses: Unknown_14175d1a0 = 0x14175d1a0
// uses: Unknown_1418aeb10 = 0x1418aeb10
// uses: GUObjectArray_Objects = 0x142eee4a0
// uses: GUObjectArray_Num = 0x142eee4b4
#include "types/UNextSingleton.h"
#include "types/ABU_UpgradeLineActor.h"
#include "types/ATS_Manager.h"
#include "types/FSetBitIterator.h"
#include "types/FStringIntMap.h"

struct FDelegateHandle { uint64 ID; };

struct Unknown_140465bc0
{
    void* object;                       // 0x00
    void* first;                        // 0x08
    uint8 unknown_10[0x20];
    void* second;                       // 0x30
    uint8 unknown_38[0x10];
    FDelegateHandle value;              // 0x48
    bool active;                        // 0x50
    void Unknown_140465bc0_Release();
};

struct FActorIteratorState
{
    int32 Flags;                        // 0x00
    uint8 pad_04[4];
    Unknown_140465bc0 Allocator;        // 0x08
    void* CurrentObject;                // 0x58 (relative to FActorIteratorState: 0x30 inside? Wait: rbp+0x10 is state, rbp+0x18 is Allocator, rbp+0x34 is reachedEnd, rbp+0x40 is CurrentObject)
};

// Exact layout of FActorIterator on stack at rbp+0x10:
// +0x00: Flags (int32)
// +0x08: Object (void*)  [rbp+0x18] -> Unknown_140465bc0
// +0x10: FirstArray (void**) [rbp+0x20]
// +0x18: FirstNum (int32) [rbp+0x28]
// +0x20: Index (int32) [rbp+0x30]
// +0x24: ReachedEnd (bool) [rbp+0x34]
// +0x28: Consumed (int32) [rbp+0x38]
// +0x30: CurrentObject (void*) [rbp+0x40]
// +0x38: SecondArray (void**) [rbp+0x48]
// +0x40: SecondNum (int32) [rbp+0x50]
// +0x50: DelegateHandle (FDelegateHandle) [rbp+0x60]
// +0x58: Active (bool) [rbp+0x68]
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

struct FLoadBounds
{
    double MinX;
    double MinY;
    double MinZ;
    double MaxX;
    double MaxY;
    double MaxZ;
};

struct Unknown_140468960Class
{
    int32 unknown_00;
    int32 count;
    TArray<void*> items;
    void* parent;
    FLoadBounds bounds;
    uint8 pad_50[0x2b0];

    void Unknown_140468960(void* item);
};

struct FSetElementId
{
    int32 Index;
};

struct FHashAllocator
{
    int32 Inline[2];
    FSetElementId* Secondary;
};

struct FStringPtrPair
{
    FString Key;
    void* Value;
    int32 HashNextId;
    int32 HashIndex;
};

struct FStringPtrMap
{
    FStringPtrPair* Data;
    int32 Num;
    int32 Max;
    FAllocationBits AllocationFlags;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    FHashAllocator Hash;
    int32 HashSize;
};

struct FStringPtrInit
{
    FString* Key;
    void** Value;
};

void* FMemory_Malloc(uint64 size, uint32 alignment);
void FMemoryFree(void* memory);
void FMemoryMove(void* dst, const void* src, uint64 size);
void ResetNextSingletonGlobal();
void Unknown_1402ff420(void* arr, int32 prevNum);
void Unknown_141766e40(void* object, FDelegateHandle value);
void sub_1404748d0(void* map, int32 slack);
void FreeStringIntMap(void* map, int32 slack);
FString* FNameToString(const FName* name, FString* outString);
void FStringResize(FString* str, int32 newMax, int32 extra);
uint32 StrihashDeprecated(const wchar_t* text);
int32 FCString_Stricmp(const wchar_t* a, const wchar_t* b);
void FindFirstSetBit(FSetBitIterator* it);

void* sub_14049dfd0();
void* sub_1404afb70();
void* sub_1404abc60();
void* sub_140466f80(void* dst, const void* src);
void sub_14047e8d0(void* sysActors, void* actor);
bool sub_140471140(void* cache);
bool sub_140471b30(void* ctrl);
void* Unknown_14189e9c0();
void* Unknown_141774da0();
void Unknown_1402e0ad0(void* iter, void* world, void* cls);
void Unknown_1402e14f0(void* iter);
void* Unknown_1405b20f0(void* obj);
void Unknown_14045dc10(void* iter, void* world, void* cls, int32 flags);
bool Unknown_14045d2b0(void* actor);
bool Unknown_14045d350(void* actor);
void Unknown_14045dca0(void* map, int32 slack, int32 extra);
void Unknown_14045c370(void* map, int32* outId, FStringPtrInit* pair, bool* alreadyPresent);
bool Unknown_1402396a0(void* obj);
void* Unknown_141187090(void* obj);
void* Unknown_14175d1a0(void* obj);
void* Unknown_1418aeb10();
extern "C" uint8** GUObjectArray_Objects;
extern "C" int32 GUObjectArray_Num;

static inline FSetElementId* GetHashAllocation(FHashAllocator* hash)
{
    uint64 a = reinterpret_cast<uint64>(hash->Secondary);
    return reinterpret_cast<FSetElementId*>(a | (-(int64)!a & reinterpret_cast<uint64>(hash->Inline)));
}

static inline void** FindTunnelInMap(FStringPtrMap& tunnelMap, const FString& keyCopy)
{
    if (tunnelMap.Num - tunnelMap.NumFreeIndices)
    {
        uint32 hash = StrihashDeprecated(keyCopy.Text.Num ? keyCopy.Text.Data : L"");
        FSetElementId id = GetHashAllocation(&tunnelMap.Hash)[hash & (tunnelMap.HashSize - 1)];
        while (id.Index != -1)
        {
            FStringPtrPair& pair = tunnelMap.Data[id.Index];
            if (FCString_Stricmp(pair.Key.Text.Num ? pair.Key.Text.Data : L"", keyCopy.Text.Num ? keyCopy.Text.Data : L"") == 0)
                return &pair.Value;
            id.Index = tunnelMap.Data[id.Index].HashNextId;
        }
    }
    return nullptr;
}

static inline void AdvanceActorIterator(FActorIterator& it)
{
    int32 total = it.ObjectArrayNum + it.DynamicArrayNum;
    while (++it.Index < total)
    {
        void* obj = (it.Index < it.ObjectArrayNum)
            ? it.ObjectArray[it.Index]
            : it.DynamicArray[it.Index - it.ObjectArrayNum];
        ++it.Consumed;
        if (!obj)
            continue;
        void* actor = Unknown_141187090(obj);
        if (!actor)
            continue;
        uint8* actorBytes = static_cast<uint8*>(actor);
        if (it.Flags & 1)
        {
            int32 objIdx = *reinterpret_cast<int32*>(static_cast<uint8*>(obj) + 0xc);
            uint8* item = nullptr;
            if (objIdx < GUObjectArray_Num)
            {
                uint8* chunk = GUObjectArray_Objects[objIdx >> 16];
                item = chunk + static_cast<uint32>(objIdx & 0xffff) * 24;
            }
            if ((*reinterpret_cast<uint32*>(item + 8) >> 29) & 1)
                continue;
        }
        if ((it.Flags & 2) && !Unknown_1402396a0(obj))
            continue;
        if (it.Flags & 4)
        {
            bool flagA = (actorBytes[0x1fc] & 0x10) || (actorBytes[0x1fd] & 0x10);
            void* c0 = *reinterpret_cast<void**>(actorBytes + 0xc0);
            void* c250 = *reinterpret_cast<void**>(actorBytes + 0x250);
            bool cond1 = (!c0 || !Unknown_14175d1a0(c0) || c250 == Unknown_14175d1a0(c0));
            bool cond2 = (!c250 || *reinterpret_cast<int32*>(c250) == 2);
            if (!flagA || !(cond1 || cond2))
                continue;
        }
        if (Unknown_1405b20f0(actor) != it.World)
            continue;
        if (Unknown_141187090(obj) != *reinterpret_cast<void**>(static_cast<uint8*>(it.World) + 0x30))
        {
            uint8* cls88 = static_cast<uint8*>(Unknown_1418aeb10()) + 0x88;
            uint8* objCls = *reinterpret_cast<uint8**>(static_cast<uint8*>(obj) + 0x10);
            int32 clsIdx = *reinterpret_cast<int32*>(cls88 + 8);
            if (clsIdx <= *reinterpret_cast<int32*>(objCls + 0x90))
            {
                uint8** tree = *reinterpret_cast<uint8***>(objCls + 0x88);
                if (tree[clsIdx] == cls88)
                {
                    it.CurrentObject = obj;
                    return;
                }
            }
            continue;
        }
        it.CurrentObject = obj;
        return;
    }
    it.CurrentObject = nullptr;
    it.bReachedEnd = true;
}

static inline void AddPointer(TArray<void*>* arr, void* item)
{
    int32 index = arr->Num++;
    if (arr->Num > arr->Max)
        Unknown_1402ff420(arr, index);
    arr->Data[index] = item;
}

static inline Unknown_140468960Class* CreateSubCache()
{
    Unknown_140468960Class* cache = static_cast<Unknown_140468960Class*>(FMemory_Malloc(0x300, 0));
    if (cache)
    {
        cache->items = TArray<void*>();
        cache->count = 0;
        FLoadBounds bounds;
        bounds.MinX = 1000000.0;
        bounds.MinY = 1000000.0;
        bounds.MinZ = 1000000.0;
        bounds.MaxX = -1000000.0;
        bounds.MaxY = -1000000.0;
        bounds.MaxZ = -1000000.0;
        cache->bounds = bounds;
        cache->unknown_00 = 0;
        return cache;
    }
    return nullptr;
}

void UNextSingleton::ReasearchForStaticMeshes()
{
    Unknown_140468960Class* mainCache = static_cast<Unknown_140468960Class*>(loadCachePtr);
    if (reinterpret_cast<uint8*>(mainCache)[0] != 0)
        return;

    InitSystemsActors();

    FActorIterator it;
    Unknown_14045dc10(&it, loadData_0e0, sub_14049dfd0(), 0);
    while (!it.bReachedEnd)
    {
        void* rawActor = it.CurrentObject;
        if (!rawActor || !Unknown_14045d2b0(rawActor))
            rawActor = nullptr;
        uint8* actorBytes = static_cast<uint8*>(rawActor);
        int32 count = *reinterpret_cast<int32*>(actorBytes + 0x338);
        if (count >= 1)
        {
            ABU_UpgradeLineActor** arr = *reinterpret_cast<ABU_UpgradeLineActor***>(actorBytes + 0x330);
            ABU_UpgradeLineActor** end = arr + count;
            for (ABU_UpgradeLineActor** p = arr; p != end; ++p)
                (*p)->RefreshDetailsAfterLoad();
        }
        Unknown_1402e14f0(&it);
    }
    reinterpret_cast<Unknown_140465bc0*>(&it.World)->Unknown_140465bc0_Release();

    FStringPtrMap tunnelMap;
    tunnelMap.Data = nullptr;
    tunnelMap.Num = 0;
    tunnelMap.Max = 0;
    tunnelMap.AllocationFlags.SecondaryData = nullptr;
    tunnelMap.AllocationFlags.NumBits = 0;
    tunnelMap.AllocationFlags.MaxBits = 0;
    Unknown_14045dca0(&tunnelMap.Max, 0, 0);
    tunnelMap.Hash.Inline[0] = -1;
    tunnelMap.Hash.Inline[1] = 0;
    tunnelMap.Hash.Secondary = nullptr;
    tunnelMap.HashSize = 0;

    Unknown_14045dc10(&it, loadData_0e0, sub_1404afb70(), 0);
    while (!it.bReachedEnd)
    {
        void* actor = it.CurrentObject;
        if (!actor || !Unknown_14045d350(actor))
            actor = nullptr;
        FString nameStr;
        FName name = *reinterpret_cast<FName*>(static_cast<uint8*>(actor) + 0x18);
        FNameToString(&name, &nameStr);
        FStringPtrInit init;
        init.Key = &nameStr;
        init.Value = &actor;
        int32 outId;
        Unknown_14045c370(&tunnelMap, &outId, &init, nullptr);
        if (nameStr.Text.Data)
            FMemoryFree(nameStr.Text.Data);
        Unknown_1402e14f0(&it);
    }
    reinterpret_cast<Unknown_140465bc0*>(&it.World)->Unknown_140465bc0_Release();

    TSManager = nullptr;
    bool foundManager = false;
    ATS_Manager* mgr = nullptr;
    void* mgrClass = sub_1404abc60();
    it.Flags = 0;
    it.bActive = false;
    Unknown_1402e0ad0(&it.World, loadData_0e0, mgrClass);
    it.bActive = true;
    Unknown_1402e14f0(&it);
    while (!it.bReachedEnd)
    {
        mgr = static_cast<ATS_Manager*>(it.CurrentObject);
        mgr->CalcNextIndexBasedOnIndex();
        FStringIntMap localMap;
        sub_140466f80(&localMap, reinterpret_cast<uint8*>(mgr) + 0x328);

        FSetBitIterator bitIt = { 0, 0, &localMap.Sparse.Flags, ~0u, 0, 0 };
        FindFirstSetBit(&bitIt);
        while (bitIt.CurrentBitIndex < localMap.Sparse.Flags.NumBits)
        {
            FStringIntEntry& entry = localMap.Sparse.Elements.Data[bitIt.CurrentBitIndex];
            FString keyCopy;
            if (entry.Key.Text.Num)
            {
                FStringResize(&keyCopy, entry.Key.Text.Num, 0);
                FMemoryMove(keyCopy.Text.Data, entry.Key.Text.Data, static_cast<uint64>(entry.Key.Text.Num) * 2);
            }
            if (FindTunnelInMap(tunnelMap, keyCopy) != nullptr)
            {
                uint8* tunnelBytes = static_cast<uint8*>(*FindTunnelInMap(tunnelMap, keyCopy));
                *reinterpret_cast<bool*>(tunnelBytes + 0x339) = true;
                *reinterpret_cast<int32*>(tunnelBytes + 0x328) = entry.Value;
            }
            if (keyCopy.Text.Data)
                FMemoryFree(keyCopy.Text.Data);
            bitIt.UnvisitedBitMask &= ~bitIt.Mask;
            FindFirstSetBit(&bitIt);
        }

        foundManager = true;
        if (!TSManager)
            TSManager = mgr;
        if (localMap.Hash.Secondary)
            FMemoryFree(localMap.Hash.Secondary);
        FreeStringIntMap(&localMap, 0);
        if (localMap.Sparse.Flags.SecondaryData)
            FMemoryFree(localMap.Sparse.Flags.SecondaryData);
        if (localMap.Sparse.Elements.Data)
            FMemoryFree(localMap.Sparse.Elements.Data);
        AdvanceActorIterator(it);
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

    if (foundManager)
    {
        FSetBitIterator bitIt = { 0, 0, &tunnelMap.AllocationFlags, ~0u, 0, 0 };
        FindFirstSetBit(&bitIt);
        while (bitIt.CurrentBitIndex < tunnelMap.AllocationFlags.NumBits)
        {
            uint8* tunnelBytes = static_cast<uint8*>(tunnelMap.Data[bitIt.CurrentBitIndex].Value);
            if (tunnelBytes[0x338] != 0 && tunnelBytes[0x339] == 0)
                mgr->RegisterOnLoadTunnel(reinterpret_cast<class ATS_TunnelEntrence*>(tunnelBytes));
            bitIt.UnvisitedBitMask &= ~bitIt.Mask;
            FindFirstSetBit(&bitIt);
        }
        mgr->ValidateIndex();
        reinterpret_cast<uint8*>(mgr)[0x448] = 1;
    }

    it.Flags = 0;
    it.bActive = false;
    Unknown_1402e0ad0(&it.World, loadData_0e0, Unknown_14189e9c0());
    it.bActive = true;
    Unknown_1402e14f0(&it);
    while (!it.bReachedEnd)
    {
        sub_14047e8d0(systemsActors_040, it.CurrentObject);
        sub_14047e8d0(systemsActors_048, it.CurrentObject);
        AdvanceActorIterator(it);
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

    it.Flags = 0;
    it.bActive = false;
    Unknown_1402e0ad0(&it.World, loadData_0e0, Unknown_141774da0());
    it.bActive = true;
    Unknown_1402e14f0(&it);
    while (!it.bReachedEnd)
    {
        sub_14047e8d0(systemsActors_050, it.CurrentObject);
        sub_14047e8d0(systemsActors_058, it.CurrentObject);
        AdvanceActorIterator(it);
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

    {
        Unknown_140468960Class* cache = static_cast<Unknown_140468960Class*>(loadCachePtr);
        AddPointer(&cache->items, systemsActors_040);
        cache->count++;
    }
    {
        Unknown_140468960Class* cache = static_cast<Unknown_140468960Class*>(loadCachePtr);
        AddPointer(&cache->items, systemsActors_048);
        cache->count++;
    }
    {
        Unknown_140468960Class* cache = static_cast<Unknown_140468960Class*>(loadCachePtr);
        AddPointer(&cache->items, systemsActors_050);
        cache->count++;
    }
    {
        Unknown_140468960Class* cache = static_cast<Unknown_140468960Class*>(loadCachePtr);
        AddPointer(&cache->items, systemsActors_058);
        cache->count++;
    }

    gridReady = sub_140471140(loadCachePtr);
    if (gridReady == true)
    {
        Unknown_140468960Class** sub70 = reinterpret_cast<Unknown_140468960Class**>(unknown_069 + 0x07);
        Unknown_140468960Class** sub78 = reinterpret_cast<Unknown_140468960Class**>(unknown_069 + 0x0f);
        Unknown_140468960Class** sub80 = reinterpret_cast<Unknown_140468960Class**>(unknown_069 + 0x17);
        Unknown_140468960Class** sub88 = reinterpret_cast<Unknown_140468960Class**>(unknown_069 + 0x1f);

        *sub70 = CreateSubCache();
        *sub78 = CreateSubCache();
        *sub80 = CreateSubCache();
        *sub88 = CreateSubCache();

        (*sub70)->parent = loadCachePtr;
        (*sub70)->bounds = static_cast<Unknown_140468960Class*>(loadCachePtr)->bounds;
        (*sub78)->parent = loadCachePtr;
        (*sub78)->bounds = static_cast<Unknown_140468960Class*>(loadCachePtr)->bounds;
        (*sub80)->parent = loadCachePtr;
        (*sub80)->bounds = static_cast<Unknown_140468960Class*>(loadCachePtr)->bounds;
        (*sub88)->parent = loadCachePtr;
        (*sub88)->bounds = static_cast<Unknown_140468960Class*>(loadCachePtr)->bounds;

        (*sub70)->Unknown_140468960(systemsActors_040);
        (*sub78)->Unknown_140468960(systemsActors_048);
        (*sub80)->Unknown_140468960(systemsActors_050);
        (*sub88)->Unknown_140468960(systemsActors_058);

        bool* stateFlags = reinterpret_cast<bool*>(&loadState_090);
        stateFlags[0] = sub_140471140(*sub70);
        stateFlags[1] = sub_140471140(*sub78);
        stateFlags[2] = sub_140471140(*sub80);
        stateFlags[3] = sub_140471140(*sub88);

        if (gridReady && stateFlags[0] && stateFlags[1] && stateFlags[2] && stateFlags[3])
        {
            uint8* ctrl = static_cast<uint8*>(FMemory_Malloc(0x48, 0));
            if (ctrl)
            {
                *reinterpret_cast<int32*>(ctrl + 0x18) = 9;
                uint8* inner = static_cast<uint8*>(FMemory_Malloc(0x2a8, 0));
                *reinterpret_cast<uint8**>(ctrl + 0x28) = inner;
                *reinterpret_cast<uint8**>(inner) = ctrl;
                ResetNextSingletonGlobal();
                *reinterpret_cast<int32*>(ctrl + 0x30) = 0;
            }
            uint8** ctrlSlot = reinterpret_cast<uint8**>(unknown_094 + 4);
            *ctrlSlot = ctrl;
            *reinterpret_cast<UNextSingleton**>(ctrl + 0x20) = this;
            loadFlag_0aa = true;
            uint8* helper = static_cast<uint8*>(FMemory_Malloc(0x20, 0));
            *reinterpret_cast<uint8**>(unknown_094 + 12) = helper;
            *reinterpret_cast<UNextSingleton**>(helper + 0x18) = this;
            loadFlag_0a8 = true;
            *reinterpret_cast<Unknown_140468960Class**>(*ctrlSlot + 0x00) = *sub80;
            *reinterpret_cast<Unknown_140468960Class**>(*ctrlSlot + 0x08) = *sub88;
            *reinterpret_cast<Unknown_140468960Class**>(*ctrlSlot + 0x10) = *sub78;
            unknown_0ab[0] = sub_140471b30(*ctrlSlot);
        }
    }

    tunnelMap.HashSize = 0;
    if (tunnelMap.Hash.Secondary)
        FMemoryFree(tunnelMap.Hash.Secondary);
    sub_1404748d0(&tunnelMap, 0);
    if (tunnelMap.AllocationFlags.SecondaryData)
        FMemoryFree(tunnelMap.AllocationFlags.SecondaryData);
    if (tunnelMap.Data)
        FMemoryFree(tunnelMap.Data);
}
