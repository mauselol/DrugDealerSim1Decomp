// address: 0x14048f1f0
// name: ATS_Manager::SpawnEntranceAndRegister
// attempt: 67 of 966 bytes right, 86 of 218 instructions match
// uses: StrihashDeprecated = 0x14023a210
// uses: FCString_Stricmp = 0x1402e0990
// uses: ATS_Manager::RegisterOnLoadTunnel = 0x140488770
// uses: UNextSingletonStaticClass = 0x1404a27b0
// uses: sub_1404afb70 = 0x1404afb70
// uses: FMemoryFree = 0x1404ec100
// uses: FNameToString = 0x1405cb260
// uses: IsValidLowLevelFast = 0x14073e880
// uses: GetPlayerCharacter = 0x141383660
// uses: SpawnActor = 0x141444250
// uses: InitSpawnParameters = 0x141752890
// uses: ZeroVector = 0x142ddaac0
// uses: GEngine = 0x142fdd7b0
#include "types/ATS_Manager.h"
#include "types/UNextSingleton.h"
#include <intrin.h>

struct FClassBaseChain { FClassBaseChain** Bases; int32 Depth; };
class UClass
{
public:
    uint8 unknown[0x30];
    UClass* Super;
    uint8 unknown38[0x50];
    FClassBaseChain Chain;
};
struct FUObjectBase { void* VTable; int32 Flags, Index; UClass* Class; FName Name; };
struct FEngineBase { uint8 unknown[0x288]; FUObjectBase* GameSingleton; };
struct USceneComponent { uint8 unknown[0x190]; float Translation[4]; };
struct ACharacter { uint8 unknown[0x158]; USceneComponent* RootComponent; };
struct SpawnParameters
{
    FName Name;
    void* Template;
    void* Owner;
    void* Instigator;
    void* OverrideLevel;
    uint8 CollisionHandling;
    uint16 Flags;
    uint32 ObjectFlags;
};
struct FEntry { FString Key; int32 Value; int32 Padding; int32 HashNextId, HashIndex; };
struct FEntranceMap
{
    TArray<FEntry> Elements;
    uint8 unknown[0x24];
    int32 NumFreeIndices;
    int32 Inline[2];
    int32* Secondary;
    int32 HashSize;
};
extern FVector ZeroVector;
extern FEngineBase* GEngine;
ACharacter* GetPlayerCharacter(const void*, int32);
uint8* UNextSingletonStaticClass();
UClass* sub_1404afb70();
bool IsValidLowLevelFast(const void*);
void InitSpawnParameters(SpawnParameters*);
FUObjectBase* SpawnActor(void*, UClass*, const FVector*, const FRotator*, const SpawnParameters&);
void FNameToString(const FName*, FString*);
uint32 StrihashDeprecated(const wchar_t*);
int32 FCString_Stricmp(const wchar_t*, const wchar_t*);
void FMemoryFree(void*);

namespace
{
struct FNameString : FString
{
    __forceinline FNameString(FName name) { FNameToString(&name, this); }
    __forceinline ~FNameString() { if (Text.Data) FMemoryFree(Text.Data); }
};
}

static inline bool IsA(FUObjectBase* object, UClass* type)
{
    auto& chain = object->Class->Chain;
    auto& target = type->Chain;
    return target.Depth <= chain.Depth && chain.Bases[target.Depth] == &target;
}

static __forceinline UNextSingleton* Singleton()
{
    auto obj = GEngine->GameSingleton;
    if (obj && IsA(obj, (UClass*)UNextSingletonStaticClass()) && IsValidLowLevelFast(obj))
        return (UNextSingleton*)obj;
    return nullptr;
}

static __forceinline FVector PlayerLocation()
{
    auto singleton = Singleton();
    if (!singleton) return {0.f, 0.f, 1000.f};
    auto player = GetPlayerCharacter(singleton->loadData_0e0, 0);
    if (!player) return {0.f, 0.f, 1000.f};
    FVector result;
    if (player->RootComponent)
    {
        auto v = _mm_loadu_ps(player->RootComponent->Translation);
        _mm_store_ss(&result.X, v);
        _mm_store_ss(&result.Y, _mm_shuffle_ps(v, v, 0x55));
        _mm_store_ss(&result.Z, _mm_shuffle_ps(v, v, 0xaa));
    }
    else result = ZeroVector;
    return result;
}

static inline UClass* EntranceType(const TSubclassOf<ATS_TunnelEntrence>& type)
{
    auto base = sub_1404afb70();
    for (auto current = type.Class; current; current = current->Super)
        if (current == base) return type.Class;
    return nullptr;
}

static __forceinline ATS_TunnelEntrence* Spawn(void* world, UClass* type, const FVector& location,
                                               const FRotator& rotation, const SpawnParameters& params)
{
    auto actor = SpawnActor(world, type, &location, &rotation, params);
    return actor && IsA(actor, sub_1404afb70()) ? (ATS_TunnelEntrence*)actor : nullptr;
}

static inline const wchar_t* Chars(const FString& text)
{
    return text.Text.Num ? text.Text.Data : L"";
}

static inline bool Contains(const FEntranceMap& map, const FString& key)
{
    if (map.Elements.Num != map.NumFreeIndices)
    {
        int32 hash = StrihashDeprecated(Chars(key));
        uint64 address = (uint64)map.Secondary;
        auto buckets = (int32*)(address | (-(int64)!address & (uint64)map.Inline));
        for (int32 i = buckets[hash & (map.HashSize - 1)]; i != -1; i = map.Elements.Data[i].HashNextId)
            if (!FCString_Stricmp(Chars(map.Elements.Data[i].Key), Chars(key))) return true;
    }
    return false;
}

void ATS_Manager::SpawnEntranceAndRegister()
{
    TempDebA = false;
    TempDebB = false;
    TempDebC = false;
    FVector location = PlayerLocation();
    SpawnParameters params;
    InitSpawnParameters(&params);
    params.CollisionHandling = 1;
    FRotator rotation = {};
    auto singleton = Singleton();
    using GetWorld = void* (*)(ATS_Manager*);
    void* world = singleton ? singleton->loadData_0e0 : (*(GetWorld**)this)[0x140 / sizeof(void*)](this);
    ATS_TunnelEntrence* entrance;
    if (!EntranceClass.Class || !EntranceType(EntranceClass))
        entrance = Spawn(world, sub_1404afb70(), location, rotation, params);
    else
        entrance = Spawn(world, EntranceType(EntranceClass), location, rotation, params);
    auto registered = entrance;
    RegisterOnLoadTunnel(registered);
    FNameString text(((FUObjectBase*)entrance)->Name);
    // NOTE: the game looks up the name and discards the result.
    Contains(*(FEntranceMap*)EntDataIndex_raw, text);
}
