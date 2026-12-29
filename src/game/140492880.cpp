// address: 0x140492880
// name: ATS_Manager::Tick
// uses: Unknown_1411954d0 = 0x1411954d0
// uses: Unknown_140476270 = 0x140476270
// uses: ATS_Manager::GetCurrentGameTime = 0x1404772a0
// uses: ATS_Manager::Unknown_14046df80 = 0x14046df80
#include "types/ATS_Manager.h"

void Unknown_1411954d0(void* actor, float deltaTime);
double Unknown_140476270();

// The game sets rcx = this before each call to Unknown_140476270, but the
// function ignores it and its solved file declares no parameter for it.
// Cast the call to pass the unused argument without editing that file.

void ATS_Manager::Tick(float deltaTime)
{
    Unknown_1411954d0(this, deltaTime);
    if (!InstanceReady)
        return;
    if (lastRecalcDay < 0.0)
        lastRecalcDay = ((double (*)(void*))Unknown_140476270)(this);
    ++NonCalcFrames;
    NonCalcTime += deltaTime;
    if (NonCalcFrames >= StateRecalcMinFrames || NonCalcTime >= StateRecalcMinTime)
    {
        double now = ((double (*)(void*))Unknown_140476270)(this);
        double elapsed = now - lastRecalcDay;
        if (lastRecalcDay > now)
            elapsed = 24.0 - lastRecalcDay + now;
        elapsed = elapsed > 0.0 ? elapsed : 0.0;
        if (elapsed > 0.0)
        {
            float gameTime = GetCurrentGameTime();
            Unknown_14046df80(elapsed, gameTime);
            lastRecalcDay = now;
        }
        NonCalcFrames = 0;
        NonCalcTime = 0.0f;
    }
}
