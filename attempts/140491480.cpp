// address: 0x140491480
// name: ALockpickPuzzle::Tick
// attempt: 1133 of 1195 bytes right, 228 of 242 instructions match
// uses: ALockpickPuzzle::GetCurrentResistance = 0x140477630
// uses: ALockpickPuzzle::IsBobbyPinInUnlockZone = 0x14047d590
// uses: ALockpickPuzzle::Unknown_140482830 = 0x140482830
// uses: ALockpickPuzzle::RandomizeShake = 0x1404853d0
// uses: Lerp = 0x140495e80
// uses: InverseLerp = 0x140499230
// uses: ALockpickPuzzle::UnlockedDone = 0x1404a32a0
// uses: Unknown_1411954d0 = 0x1411954d0
#include "types/ALockpickPuzzle.h"

void Unknown_1411954d0(ALockpickPuzzle*, float);
float InverseLerp(float, float, float, bool);
float Lerp(float, float, float);

static __forceinline float Progress(float time, float duration)
{
    if (0.f > duration) return 1.f - InverseLerp(duration, 0.f, time, false);
    if (!(time > 0.f)) return 0.f;
    if (time >= duration) return 1.f;
    return time / duration;
}

static inline float ShakeAngle(float progress, const float& amplitude)
{
    if (progress > .5f) progress = 1.f - progress;
    return Lerp(0.f, amplitude, progress * 2.f);
}

void ALockpickPuzzle::Tick(float deltaTime)
{
    Unknown_1411954d0(this, deltaTime);
    if (boobyPinBroke) return;
    tempTimer += deltaTime;
    if (flag440 == true)
    {
        // The shared layout still declares this floating-point timer as int32.
        float& delay = reinterpret_cast<float&>(unknown_454);
        if (flag441 == true)
        {
            shakeTimer += deltaTime * 1000.f;
            float progress = Progress(shakeTimer, shakeDuration);
            if (progress < 1.f)
            {
                screwDriverAngle = ShakeAngle(progress, shakeAmplitude);
                if (flag36a == true)
                    Unknown_140482830(deltaTime / difficultyTimeMargins.Data[difficultyLevel] *
                                      difficultyHealthDrops.Data[difficultyLevel] * baseShakeDamageFactor, false);
            }
            else
            {
                if (unknown_444 > 0)
                {
                    --unknown_444;
                    RandomizeShake();
                }
                else
                {
                    screwDriverAngle = 0.f;
                    delay += deltaTime;
                    if (delay >= releaseDelay)
                    {
                        delay = 0.f;
                        flag440 = flag441 = false;
                    }
                }
            }
        }
        if (unknown_458[0] == 1)
        {
            unknown_470 += deltaTime;
            if (screwDriverAngle > 0.f)
            {
                float fraction = 1.f - Progress(unknown_470, releaseDuration);
                if (fraction < 1.f)
                {
                    screwDriverAngle = Lerp(0.f, releaseScrewDriverAngle, fraction);
                    return;
                }
                screwDriverAngle = 0.f;
            }
            else
            {
                delay += deltaTime;
                if (delay >= releaseDelay)
                {
                    delay = 0.f;
                    unknown_458[0] = 0;
                    flag440 = false;
                }
            }
        }
    }
    else if (flag43d == true)
    {
        float resistance = GetCurrentResistance();
        float duration = difficultyUnlockingTimes.Data[difficultyLevel];
        float limit = Lerp(0.f, 90.2f, 1.f - resistance);
        resistanceAngle = limit;
        float speed = baseScrewDriverSpeed / duration;
        screwDriverAngle += (speed > 0.f ? speed : 0.f) * deltaTime;
        if (screwDriverAngle >= limit)
        {
            if (unknown_478 < 0.f) unknown_478 = tempTimer;
            screwDriverAngle = limit;
            flag47c = true;
            if (!IsBobbyPinInUnlockZone())
            {
                if (isTakingDamage == true)
                {
                    shakeTimer += deltaTime * 1000.f;
                    float progress = Progress(shakeTimer, shakeDuration);
                    if (progress < 1.f) screwDriverAngle = limit + ShakeAngle(progress, shakeAmplitude);
                    else RandomizeShake();
                }
                Unknown_140482830(deltaTime / difficultyTimeMargins.Data[difficultyLevel] *
                                  difficultyHealthDrops.Data[difficultyLevel], true);
            }
            else if (!(screwDriverAngle < 89.5f))
            {
                screwDriverAngle = 90.f;
                if (!(bobbyPinHealth <= 0.f))
                {
                    isUnlocked = true;
                    flag440 = true;
                    flag43d = false;
                    UnlockedDone();
                }
            }
        }
    }
    else if (screwDriverAngle > 0.f)
        screwDriverAngle -= baseScrewDriverSpeed / difficultyUnlockingTimes.Data[difficultyLevel] * deltaTime;
    else if (screwDriverAngle < 0.f)
        screwDriverAngle = 0.f;
}
