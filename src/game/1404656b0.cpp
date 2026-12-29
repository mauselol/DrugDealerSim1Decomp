// address: 0x1404656b0
// name: UWTACFactorsComponent_Constructor
// uses: Unknown_14073aa70 = 0x14073aa70
// uses: Unknown_14126f590 = 0x14126f590
// uses: VTable_141fa58a8 = 0x141fa58a8
// uses: VTable_141fa5c60 = 0x141fa5c60
// uses: TArrayFloatResizeGrow = 0x1402468e0
#include "types/UWTACFactorsComponent.h"

void* Unknown_14073aa70(void* self);
void Unknown_14126f590(void* self, void* arg);
extern uint64 VTable_141fa58a8;
extern uint64 VTable_141fa5c60;
void TArrayFloatResizeGrow(void* arr, int32 prevNum);

void* UWTACFactorsComponent_Constructor(UWTACFactorsComponent* self)
{
    void* first = Unknown_14073aa70(self);
    Unknown_14126f590(self, first);
    self->targetFloatsCount = 1000;
    *(int32*)((uint8*)self + 0x10c) = 0;
    ((uint8*)self)[0x3c] |= 2;
    *(void**)self = (void*)&VTable_141fa58a8;
    TArray<float>* arr = &self->factorFloats;
    *(void**)((uint8*)self + 0xf0) = nullptr;
    *(void**)((uint8*)self + 0x28) = (void*)&VTable_141fa5c60;
    arr->Num = 0;
    arr->Max = 0;
    self->saveT1 = 0;
    self->serializedFloatsObjects = 0;
    *(float*)((uint8*)self + 0x110) = 15.0f;
    *(float*)((uint8*)self + 0x114) = 0.0f;
    *(float*)((uint8*)self + 0x118) = 0.1f;
    *(float*)((uint8*)self + 0x11c) = 8.0f;
    *(float*)((uint8*)self + 0x120) = 0.0f;
    *(int32*)((uint8*)self + 0x124) = 0;
    self->sunOrbit = -1.0f;
    self->sunOrbitAngle = 66.5f;
    self->sunOrbitDistance = 1.0f;
    self->sunLumens = 0.0f;
    self->brightnessLevel = 0.0f;
    self->moonOrbit = -1.0f;
    self->moonOrbitAngle = 45.0f;
    self->orbitPhase = 0.0f;
    self->atmosphereSunReflections = 0.0f;
    self->sunPower = 0.0f;
    self->starsIntensity = 0.0f;
    self->rainValue = 0.0f;
    self->cloudsLevel = 0.0f;
    self->sunRaysAngle = 0.0f;
    self->isRaining = false;
    self->fogState = false;
    self->fogLevel = 0.0f;
    *(uint16*)((uint8*)self + 0x16c) = 0;
    for (int64 i = 0; i < 10000; ++i)
    {
        int32 index = arr->Num++;
        if (arr->Num > arr->Max)
            TArrayFloatResizeGrow(arr, index);
        arr->Data[index] = 0.0f;
    }
    return self;
}
