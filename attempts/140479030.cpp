// address: 0x140479030
// name: UNextSingleton::GetPlayerLocation
// attempt: 22 of 149 bytes right, 19 of 38 instructions match
// uses: GetPlayerCharacter = 0x141383660
// uses: ZeroVector = 0x142ddaac0
#include "types/UNextSingleton.h"
#include <intrin.h>

// Layout copy of FVector used so this attempt keeps the game's stack shape;
// the global at 0x142ddaac0 is the engine's FVector.
struct FLocation
{
    float X, Y, Z;
};

struct FTransform
{
    uint8 unknown_000[0x10];
    FLocation Translation;
};

struct USceneComponent
{
    uint8 unknown_000[0x180];
    FTransform ComponentToWorld;
};

struct ACharacter
{
    uint8 unknown_000[0x158];
    USceneComponent* RootComponent;                             // 0x158
};

extern FLocation ZeroVector;
struct ACharacter* GetPlayerCharacter(const void* worldContext, int32 playerIndex);

static __forceinline FLocation GetComponentLocation(const USceneComponent* component)
{
    __m128 v = _mm_loadu_ps(&component->ComponentToWorld.Translation.X);
    FLocation location;
    _mm_store_ss(&location.X, v);
    _mm_store_ss(&location.Y, _mm_shuffle_ps(v, v, 0x55));
    _mm_store_ss(&location.Z, _mm_shuffle_ps(v, v, 0xaa));
    return location;
}

FVector UNextSingleton::GetPlayerLocation()
{
    ACharacter* player = GetPlayerCharacter(loadData_0e0, 0);
    if (player != nullptr)
    {
        FLocation location = player->RootComponent != nullptr
                                 ? GetComponentLocation(player->RootComponent)
                                 : ZeroVector;
        FVector result;
        result.X = location.X;
        result.Y = location.Y;
        result.Z = location.Z;
        return result;
    }
    return FVector{0.0f, 0.0f, 1000.0f};
}
