// address: 0x140466340
// name: Unknown_140466340
// The name is ours, from another solved file, not the game's.
// The offsets freed are exactly the arrays of UCepWeatherComponent (guess: its destructor).
// uses: FMemoryFree = 0x1404ec100
// uses: Unknown_1402b2930 = 0x1402b2930
#include "types/UCepWeatherComponent.h"

void FMemoryFree(void* ptr);
void Unknown_1402b2930(void* ptr);

template <class T> static inline void FreeData(TArray<T>& list)
{
    if (list.Data)
        FMemoryFree(list.Data);
}

void Unknown_140466340(void* ptr)
{
    UCepWeatherComponent* self = (UCepWeatherComponent*)ptr;
    // An array at 0x398, still inside unknown_390.
    FreeData(*(TArray<uint8>*)(self->unknown_390 + 0x8));
    FreeData(self->instabilityFactors);
    FreeData(self->impactB);
    FreeData(self->impactA);
    FreeData(self->seasonB);
    FreeData(self->seasonA);
    FreeData(self->seasonStormOffset);
    FreeData(self->seasonStormLength);
    FreeData(self->seasonRainDensityB);
    FreeData(self->seasonRainDensityA);
    FreeData(self->seasonFogDensity);
    FreeData(self->seasonFogLevels);
    FreeData(self->seasonHeatProfile);
    FreeData(self->seasonRainDetails);
    FreeData(self->seasonClouds);
    FreeData(self->seasonRainEndHour);
    FreeData(self->seasonRainStartHour);
    FreeData(self->seasonFogSet);
    FreeData(self->seasonRainSet);
    FreeData(self->seasonStormChance);
    FreeData(self->seasonCloudsDayLogs);
    FreeData(self->seasonRainDensity);
    FreeData(self->seasonCalcRainChance);
    FreeData(self->seasonRainChance);
    FreeData(self->seasonMaxTemperature);
    FreeData(self->seasonMinTemperature);
    FreeData(self->seasonBasicTemperature);
    FreeData(self->seasonScheme);
    FreeData(self->sunOrbitDistanceData);
    FreeData(self->sunOrbitData);
    FreeData(self->sunDataNoons);
    FreeData(self->sunDataSunsets);
    FreeData(self->sunDataSunrises);
    FreeData(self->Seasons);
    Unknown_1402b2930(ptr);
}
