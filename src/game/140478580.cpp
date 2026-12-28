// address: 0x140478580
// name: UCepWeatherComponent::Unknown_140478580
#include "types/UCepWeatherComponent.h"

float UCepWeatherComponent::Unknown_140478580(int32 day, int32 type, float progress)
{
    switch (type)
    {
    case 0: return seasonBasicTemperature.Data[day];
    case 1: return seasonMinTemperature.Data[day];
    case 2: return seasonMaxTemperature.Data[day];
    case 3: return sunDataSunrises.Data[day];
    case 4: return sunDataSunsets.Data[day];
    case 5: return sunDataNoons.Data[day];
    case 6: return sunOrbitData.Data[day];
    case 7: return sunOrbitDistanceData.Data[day];
    case 8: return seasonRainChance.Data[day];
    case 9: return seasonRainDensity.Data[day];
    case 10: return seasonStormChance.Data[day];
    default:
    if (type >= 11 && type <= 14)
    {
        float a = Unknown_140478580(day, 3, 0.0f);
        float b = Unknown_140478580(day, 4, 0.0f);
        float c = Unknown_140478580(day, 5, 0.0f);
        float diff = b - c;
        if (type == 11)
            return a - (c - a) * progress;
        if (type == 12)
            return progress * 0.5f * diff + a;
        if (type == 13)
            return diff * progress + b;
        return b - progress * 0.5f * diff;
    }
    return 0.0f;
    }
}
