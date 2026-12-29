// address: 0x14048f1f0
// name: ATS_Manager::SpawnEntranceAndRegister
// uses: GEngine = 0x142fdd7b0
// uses: ZeroVector = 0x142ddaac0
// uses: UNextSingletonStaticClass = 0x1404a27b0
// uses: ATS_TunnelEntrenceStaticClass = 0x1404afb70
// uses: IsValidLowLevelFast = 0x14073e880
// uses: GetPlayerCharacter = 0x141383660
// uses: SpawnActor = 0x141444250
// uses: ??0FActorSpawnParameters@@QEAA@XZ = 0x141752890
// uses: ATS_Manager::RegisterOnLoadTunnel = 0x140488770
// uses: FNameToString = 0x1405cb260
// uses: StrihashDeprecated = 0x14023a210
// uses: FCString_Stricmp = 0x1402e0990
// uses: FMemoryFree = 0x1404ec100
// ATS_TunnelEntrenceStaticClass is our name for ATS_TunnelEntrence::StaticClass.
#include "types/ATS_Manager.h"
#include "types/ATS_TunnelEntrence.h"
#include "types/UNextSingleton.h"
#include <intrin.h>

struct FClassBaseChain
{
    FClassBaseChain** ClassBaseChainArray;
    int32 NumClassBasesInChainMinusOne;
};

class UClass
{
public:
    uint8 unknown_000[0x30];
    UClass* SuperStruct;                                        // 0x030
};

struct FUObjectBase
{
    void* VTable;
    int32 ObjectFlags;
    int32 InternalIndex;
    uint8* ClassPrivate;
    FName NamePrivate;
};

struct FEngineBase
{
    uint8 Padding[0x288];
    FUObjectBase* GameSingleton;
};

struct FTransform
{
    uint8 unknown_000[0x10];
    FVector Translation;
};

class USceneComponent
{
public:
    uint8 unknown_000[0x180];
    FTransform ComponentToWorld;
};

struct ACharacter
{
    uint8 unknown_000[0x158];
    USceneComponent* RootComponent;                             // 0x158
};

struct FActorSpawnParameters
{
    FName Name;
    void* Template;
    void* Owner;
    void* Instigator;
    void* OverrideLevel;
    uint8 SpawnCollisionHandlingOverride;
    uint16 Flags;
    uint32 ObjectFlags;

    FActorSpawnParameters();
};

extern FEngineBase* GEngine;
extern FVector ZeroVector;
uint8* UNextSingletonStaticClass();
UClass* ATS_TunnelEntrenceStaticClass();
bool IsValidLowLevelFast(const void* obj);
struct ACharacter* GetPlayerCharacter(const void* worldContext, int32 playerIndex);
FUObjectBase* SpawnActor(void* world, UClass* type, const FVector* location, const FRotator* rotation,
                         const FActorSpawnParameters& params);
FString* FNameToString(const FName* name, FString* outString);
uint32 StrihashDeprecated(const wchar_t* text);
int32 FCString_Stricmp(const wchar_t* a, const wchar_t* b);
void FMemoryFree(void* ptr);

static inline bool IsChildOf(const FUObjectBase* obj, const uint8* targetClass)
{
    const FClassBaseChain* objChain = (const FClassBaseChain*)(obj->ClassPrivate + 0x88);
    const FClassBaseChain* targetChain = (const FClassBaseChain*)(targetClass + 0x88);
    int32 numBases = targetChain->NumClassBasesInChainMinusOne;
    return numBases <= objChain->NumClassBasesInChainMinusOne && objChain->ClassBaseChainArray[numBases] == targetChain;
}

static inline UNextSingleton* CastNextSingleton(FUObjectBase* obj)
{
    if (obj && IsChildOf(obj, UNextSingletonStaticClass()) && IsValidLowLevelFast(obj))
    {
        return (UNextSingleton*)obj;
    }
    return 0;
}

// As in Unreal: a plain struct of floats on the stack would get a /GS cookie.
namespace {
struct FVectorValue
{
    float X, Y, Z;
    __forceinline FVectorValue() {}
    __forceinline FVectorValue(const FVector& v) : X(v.X), Y(v.Y), Z(v.Z) {}
    __forceinline FVectorValue(float x, float y, float z) : X(x), Y(y), Z(z) {}
    __forceinline operator const FVector&() const { return reinterpret_cast<const FVector&>(*this); }
};

struct FRotatorValue
{
    float Pitch, Yaw, Roll;
    __forceinline FRotatorValue(float pitch, float yaw, float roll) : Pitch(pitch), Yaw(yaw), Roll(roll) {}
    __forceinline operator const FRotator&() const { return reinterpret_cast<const FRotator&>(*this); }
};

struct FNameString : FString
{
    __forceinline FNameString(FName name) { FNameToString(&name, this); }
    __forceinline ~FNameString() { if (Text.Data) FMemoryFree(Text.Data); }
};

struct FSetElementId {
    int32 Index;
    __forceinline FSetElementId() {}
    __forceinline FSetElementId(int32 i) : Index(i) {}
    __forceinline bool IsValidId() const { return Index != -1; }
};

struct FHashAllocator {
    int32 Inline[2];
    FSetElementId* Secondary;
    __forceinline FSetElementId* GetAllocation() const
    {
        uint64 a = (uint64)Secondary;
        return (FSetElementId*)(a | (-(int64)!a & (uint64)Inline));
    }
};

struct FStringMapElement {
    FString Key;
    uint8 Value[0x8];
    FSetElementId HashNextId;
    int32 HashIndex;
};

static __forceinline const wchar_t* Chars(const FString& text)
{
    return text.Text.Num ? text.Text.Data : L"";
}

struct FStringMap {
    FStringMapElement* Data;
    int32 Num;
    uint8 unknown_00c[0x28];
    int32 NumFreeIndices;           // 0x34
    FHashAllocator Hash;            // 0x38
    int32 HashSize;                 // 0x48

    __forceinline FSetElementId FindId(const FString& key) const
    {
        if (Num - NumFreeIndices)
        {
            int32 hash = StrihashDeprecated(Chars(key));
            for (FSetElementId id = Hash.GetAllocation()[hash & (HashSize - 1)]; id.IsValidId(); id = Data[id.Index].HashNextId)
            {
                const FString& other = Data[id.Index].Key;
                if (FCString_Stricmp(Chars(other), Chars(key)) == 0)
                    return id;
            }
        }
        return FSetElementId(-1);
    }
    __forceinline bool Contains(const FString& key) const { return FindId(key).IsValidId(); }
};
}

static __forceinline FVectorValue GetComponentLocation(const USceneComponent* component)
{
    __m128 v = _mm_loadu_ps(&component->ComponentToWorld.Translation.X);
    FVectorValue location;
    _mm_store_ss(&location.X, v);
    _mm_store_ss(&location.Y, _mm_shuffle_ps(v, v, 0x55));
    _mm_store_ss(&location.Z, _mm_shuffle_ps(v, v, 0xaa));
    return location;
}

// UNextSingleton::GetPlayerLocation, inlined.
static __forceinline FVector GetPlayerLocation(const UNextSingleton* singleton)
{
    ACharacter* player = GetPlayerCharacter(singleton->loadData_0e0, 0);
    if (player != nullptr)
    {
        FVectorValue location = player->RootComponent != nullptr
                                    ? GetComponentLocation(player->RootComponent)
                                    : reinterpret_cast<const FVectorValue&>(ZeroVector);
        return location;
    }
    return FVector{0.0f, 0.0f, 1000.0f};
}

// TSubclassOf<ATS_TunnelEntrence>::operator*.
static __forceinline UClass* GetEntranceClass(const TSubclassOf<ATS_TunnelEntrence>& type)
{
    if (type.Class)
    {
        UClass* base = ATS_TunnelEntrenceStaticClass();
        for (const UClass* current = type.Class; current; current = current->SuperStruct)
            if (current == base)
                return type.Class;
    }
    return nullptr;
}

static inline bool IsA(const FUObjectBase* obj, const UClass* type)
{
    const FClassBaseChain* targetChain = (const FClassBaseChain*)((const uint8*)type + 0x88);
    const FClassBaseChain* objChain = (const FClassBaseChain*)(obj->ClassPrivate + 0x88);
    int32 numBases = targetChain->NumClassBasesInChainMinusOne;
    return numBases <= objChain->NumClassBasesInChainMinusOne && objChain->ClassBaseChainArray[numBases] == targetChain;
}

// The two spawns cast their result in slightly different ways; with one helper for both the code does not match.
static __forceinline FUObjectBase* SpawnDefaultEntrance(void* world, UClass* type, const FVector& location,
                                                        const FRotator& rotation,
                                                        const FActorSpawnParameters& params)
{
    FUObjectBase* actor = SpawnActor(world, type, &location, &rotation, params);
    if (actor && IsChildOf(actor, (const uint8*)ATS_TunnelEntrenceStaticClass()))
        return actor;
    return nullptr;
}

static __forceinline FUObjectBase* SpawnEntranceOfClass(void* world, UClass* type, const FVector& location,
                                                        const FRotator& rotation,
                                                        const FActorSpawnParameters& params)
{
    FUObjectBase* actor = SpawnActor(world, type, &location, &rotation, params);
    return actor && IsA(actor, ATS_TunnelEntrenceStaticClass()) ? actor : nullptr;
}

// The virtual at 0x140 of an actor.
static __forceinline void* GetWorld(ATS_Manager* actor)
{
    using GetWorldFunction = void* (*)(ATS_Manager*);
    return (*(GetWorldFunction**)actor)[0x140 / sizeof(void*)](actor);
}

void ATS_Manager::SpawnEntranceAndRegister()
{
    TempDebA = false;
    TempDebB = false;
    TempDebC = false;

    UNextSingleton* singleton = CastNextSingleton(GEngine->GameSingleton);
    FVectorValue location;
    if (singleton)
        location = GetPlayerLocation(singleton);
    else
        location = FVectorValue(0.0f, 0.0f, 1000.0f);

    FActorSpawnParameters params;
    params.SpawnCollisionHandlingOverride = 1;
    FRotatorValue rotation(0.0f, 0.0f, 0.0f);

    UNextSingleton* worldSingleton = CastNextSingleton(GEngine->GameSingleton);
    void* world = worldSingleton ? worldSingleton->loadData_0e0 : GetWorld(this);

    FUObjectBase* entrance;
    if (!GetEntranceClass(EntranceClass))
        entrance = SpawnDefaultEntrance(world, ATS_TunnelEntrenceStaticClass(), location, rotation, params);
    else
        entrance = SpawnEntranceOfClass(world, GetEntranceClass(EntranceClass), location, rotation, params);

    RegisterOnLoadTunnel((ATS_TunnelEntrence*)entrance);

    // NOTE: the game looks the name up and discards the result.
    ((const FStringMap*)EntDataIndex_raw)->Contains(FNameString(entrance->NamePrivate));
}
