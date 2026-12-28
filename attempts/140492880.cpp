// address: 0x140492880
// name: ATS_Manager::Unknown_140492880
// attempt: 94 of 250 bytes right, 29 of 55 instructions match
// uses: Unknown_1411954d0 = 0x1411954d0
// uses: Unknown_140476270 = 0x140476270
// uses: ATS_Manager::GetCurrentGameTime = 0x1404772a0
// uses: sub_14046df80 = 0x14046df80
#include "types/ATS_Manager.h"

void Unknown_1411954d0(void* self);
double Unknown_140476270();
void sub_14046df80(ATS_Manager* manager, double elapsedDays, double gameTime);

static inline double DaysSince(double last, double now)
{
    double elapsed = now - last;
    if (last > now)
        elapsed = 24.0 - last + now;
    return elapsed > 0.0 ? elapsed : 0.0;
}

void ATS_Manager::Unknown_140492880(float deltaTime)
{
    Unknown_1411954d0(this);
    if (!InstanceReady)
        return;
    if (lastRecalcDay < 0.0)
        lastRecalcDay = Unknown_140476270();
    ++NonCalcFrames;
    NonCalcTime += deltaTime;
    if (NonCalcFrames >= StateRecalcMinFrames || NonCalcTime >= StateRecalcMinTime)
    {
        double now = Unknown_140476270();
        double elapsed = DaysSince(lastRecalcDay, now);
        if (elapsed > 0.0)
        {
            sub_14046df80(this, elapsed, GetCurrentGameTime());
            lastRecalcDay = now;
        }
        NonCalcFrames = 0;
        NonCalcTime = 0.0f;
    }
}
