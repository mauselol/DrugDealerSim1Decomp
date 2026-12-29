// address: 0x140492880
// name: ATS_Manager::Tick
// uses: Unknown_1411954d0 = 0x1411954d0
// uses: ATS_Manager::Unknown_140476270 = 0x140476270
// uses: ATS_Manager::GetCurrentGameTime = 0x1404772a0
// uses: ATS_Manager::Unknown_14046df80 = 0x14046df80
#include "types/ATS_Manager.h"

void Unknown_1411954d0(void* actor, float deltaTime);

static inline double DaysSince(double last, double now)
{
    double elapsed = now - last;
    if (last > now)
        elapsed = 24.0 - last + now;
    return elapsed > 0.0 ? elapsed : 0.0;
}

void ATS_Manager::Tick(float deltaTime)
{
    Unknown_1411954d0(this, deltaTime);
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
            Unknown_14046df80(elapsed, GetCurrentGameTime());
            lastRecalcDay = now;
        }
        NonCalcFrames = 0;
        NonCalcTime = 0.0f;
    }
}
