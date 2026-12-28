// address: 0x140479030
// name: UNextSingleton::GetPlayerLocation
// uses: GetPlayerCharacter = 0x141383660
// uses: ZeroVector = 0x142ddaac0
#include "types/UNextSingleton.h"
#include <intrin.h>

struct FTransform
{
    uint8 unknown_000[0x10];
    FVector Translation;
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

extern FVector ZeroVector;
struct ACharacter* GetPlayerCharacter(const void* worldContext, int32 playerIndex);

// As in Unreal: a plain struct of floats on the stack would get a /GS cookie.
namespace {
struct FVectorValue
{
    float X, Y, Z;
    __forceinline FVectorValue() {}
    __forceinline operator const FVector&() const { return reinterpret_cast<const FVector&>(*this); }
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

FVector UNextSingleton::GetPlayerLocation()
{
    ACharacter* player = GetPlayerCharacter(loadData_0e0, 0);
    if (player != nullptr)
    {
        FVectorValue location = player->RootComponent != nullptr
                                    ? GetComponentLocation(player->RootComponent)
                                    : reinterpret_cast<const FVectorValue&>(ZeroVector);
        return location;
    }
    return FVector{0.0f, 0.0f, 1000.0f};
}
