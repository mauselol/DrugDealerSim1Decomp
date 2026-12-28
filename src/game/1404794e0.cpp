// address: 0x1404794e0
// name: UShiroBlueprint::GetSingleton
// uses: GEngine = 0x142fdd7b0
// uses: UNextSingletonStaticClass = 0x1404a27b0
// uses: IsValidLowLevelFast = 0x14073e880
#include "types/UShiroBlueprint.h"
#include "types/UNextSingleton.h"

struct FClassBaseChain
{
    FClassBaseChain** ClassBaseChainArray;
    int32 NumClassBasesInChainMinusOne;
};

struct FUObjectBase
{
    void* VTable;
    int32 ObjectFlags;
    int32 InternalIndex;
    uint8* ClassPrivate;
};

struct FEngineBase
{
    uint8 Padding[0x288];
    FUObjectBase* GameSingleton;
};

extern FEngineBase* GEngine;
uint8* UNextSingletonStaticClass();
bool IsValidLowLevelFast(const void* obj);

static inline bool IsChildOf(const FUObjectBase* obj, const uint8* targetClass)
{
    // 0x88 is UClass's base-chain data; no typed view of the engine class is available here.
    const FClassBaseChain* objChain = (const FClassBaseChain*)(obj->ClassPrivate + 0x88);
    const FClassBaseChain* targetChain = (const FClassBaseChain*)(targetClass + 0x88);
    int32 numBases = targetChain->NumClassBasesInChainMinusOne;
    return numBases <= objChain->NumClassBasesInChainMinusOne && objChain->ClassBaseChainArray[numBases] == targetChain;
}

static inline UNextSingleton* CastNextSingleton(FUObjectBase* obj)
{
    if (obj == nullptr || !IsChildOf(obj, UNextSingletonStaticClass()))
        return nullptr;
    return !IsValidLowLevelFast(obj) ? nullptr : (UNextSingleton*)obj;
}

UNextSingleton* UShiroBlueprint::GetSingleton()
{
    return CastNextSingleton(GEngine->GameSingleton);
}
