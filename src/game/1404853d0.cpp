// address: 0x1404853d0
// name: ALockpickPuzzle::RandomizeShake
// uses: __imp_rand = 0x141ea38b0
#include "types/ALockpickPuzzle.h"

extern "C" __declspec(dllimport) int32 rand();

static inline float RandRange(float min, float max)
{
    return min + (max - min) * ((float)rand() * (1.0f / 32767.0f));
}

void ALockpickPuzzle::RandomizeShake()
{
    float durationMax = shakeDurationBase;
    float durationMin = durationMax;
    shakeTimer = 0.0f;
    durationMin -= 5.0f;
    durationMax += 5.0f;
    if (!(durationMin >= 20.0f))
    {
        float shifted = 20.0f;
        shifted -= durationMin;
        durationMin = 20.0f;
        shifted += durationMax;
        durationMax = shifted;
        if (durationMax > 120.0f)
            durationMax = 120.0f;
    }
    if (!(durationMax <= 120.0f))
    {
        float overflow = durationMax;
        overflow -= 120.0f;
        durationMin -= overflow;
        if (durationMin < 20.0f)
            durationMin = 20.0f;
    }
    shakeDuration = RandRange(durationMin, durationMax);

    float amplitudeMax = shakeAmplitudeBase;
    float amplitudeMin = amplitudeMax;
    amplitudeMin -= 1.0f;
    amplitudeMax += 1.0f;
    if (!(amplitudeMin >= 1.5f))
    {
        float shifted = 1.5f;
        shifted -= amplitudeMin;
        amplitudeMin = 1.5f;
        shifted += amplitudeMax;
        amplitudeMax = shifted;
        if (amplitudeMax > 3.0f)
            amplitudeMax = 3.0f;
    }
    if (!(amplitudeMax <= 3.0f))
    {
        float overflow = amplitudeMax;
        overflow -= 3.0f;
        amplitudeMin -= overflow;
        if (amplitudeMin < 1.5f)
            amplitudeMin = 1.5f;
    }
    shakeAmplitude = RandRange(amplitudeMin, amplitudeMax);
}
