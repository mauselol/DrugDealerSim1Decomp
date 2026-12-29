// address: 0x140461fd0
// name: ATrainControllerCode_Constructor
// uses: Unknown_141174200 = 0x141174200
// uses: VTable_141fa8918 = 0x141fa8918
// uses: VectorOne = 0x142dab220
// uses: VectorXYZMask = 0x142dab230
#include "core.h"
#include <intrin.h>

void* Unknown_141174200(void* self);
extern char VTable_141fa8918;

struct FTransformRegisters
{
    __m128 Rotation;
    __m128 Translation;
    __m128 Scale3D;
};

extern const __m128 VectorOne;
extern const __m128 VectorXYZMask;

static __forceinline __m128 SetW1(const __m128 v)
{
    return _mm_shuffle_ps(v, _mm_movehl_ps(VectorOne, v), 0xc4);
}

static __forceinline void SetIdentity(FTransformRegisters* t)
{
    t->Rotation = SetW1(_mm_setzero_ps());
    t->Translation = _mm_setzero_ps();
    t->Scale3D = _mm_and_ps(VectorOne, VectorXYZMask);
}

template <class T> static __forceinline T& At(void* self, int32 offset) { return *(T*)((uint8*)self + offset); }

void* ATrainControllerCode_Constructor(void* self)
{
    Unknown_141174200(self);
    At<float>(self, 0x3a0) = 1200.0f;
    At<void*>(self, 0) = &VTable_141fa8918;
    At<float>(self, 0x3a4) = 15.0f;
    At<void*>(self, 0x388) = nullptr;
    At<void*>(self, 0x398) = nullptr;
    At<void*>(self, 0x5240) = nullptr;
    At<void*>(self, 0x5248) = nullptr;
    At<uint8>(self, 0x5250) = 0;
    At<int32>(self, 0x5254) = 0;
    At<void*>(self, 0x5258) = nullptr;
    At<void*>(self, 0x5260) = nullptr;
    At<uint8>(self, 0x5268) = 0;
    At<int32>(self, 0x526c) = 0;
    At<void*>(self, 0x5270) = nullptr;
    At<void*>(self, 0x5278) = nullptr;
    At<uint8>(self, 0x5280) = 0;
    At<int32>(self, 0x5284) = 0;
    At<void*>(self, 0x5288) = nullptr;
    At<void*>(self, 0x5290) = nullptr;
    At<uint8>(self, 0x5298) = 0;
    At<int32>(self, 0x529c) = 0;
    At<int32>(self, 0x390) = 0;
    At<uint8>(self, 0x3c8) = 0;
    At<void*>(self, 0x3dc) = nullptr;
    At<int32>(self, 0x3ec) = 0;
    At<uint8>(self, 0x3f4) = 0;
    At<void*>(self, 0x3f8) = nullptr;
    At<void*>(self, 0x400) = nullptr;
    At<float>(self, 0x3a8) = 1.0f;
    At<float>(self, 0x3ac) = 0.0025f;
    At<float>(self, 0x3b0) = 3000.0f;
    At<float>(self, 0x3b4) = 1.0f;
    At<float>(self, 0x3b8) = 9.0f;
    At<float>(self, 0x3bc) = 15.0f;
    At<float>(self, 0x3c0) = 0.5f;
    At<int32>(self, 0x3c4) = 1;
    SetIdentity(&At<FTransformRegisters>(self, 0x52d0));
    At<uint8>(self, 0x34) |= 2;
    At<uint8>(self, 0x5348) = 0;
    At<void*>(self, 0x5350) = nullptr;
    At<uint16>(self, 0x535c) = 0;
    At<int32>(self, 0x5360) = 0;
    At<float>(self, 0x5358) = 0.15f;
    return self;
}
