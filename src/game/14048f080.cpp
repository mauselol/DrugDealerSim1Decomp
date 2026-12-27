// address: 0x14048f080
// name: UCepWeatherComponent::SetupRain
// uses: __imp_rand = 0x141ea38b0
#include "types/UCepWeatherComponent.h"

extern "C" __declspec(dllimport) int32 rand();

static inline float RandRange(float max)
{
    return ((float)rand() * (1.0f / 32767.0f)) * max;
}

bool UCepWeatherComponent::SetupRain(int32 dayIndex, float duration, float density)
{
    float startHour = RandRange(24.0f - duration);
    seasonRainStartHour.Data[dayIndex] = startHour;
    seasonRainEndHour.Data[dayIndex] = startHour + duration;
    seasonRainDensity.Data[dayIndex] = density;
    return true;
}
