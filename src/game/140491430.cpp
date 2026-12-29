// address: 0x140491430
// name: ACepSaveTester_Tick
// uses: Unknown_1411954d0 = 0x1411954d0
#include "core.h"

void Unknown_1411954d0(void* actor, float deltaTime);

void ACepSaveTester_Tick(void* self, float amount)
{
    uint8* p = (uint8*)self;
    Unknown_1411954d0(self, amount);
    float value = *(float*)(p + 0x32c) + amount;
    *(float*)(p + 0x32c) = value;
    if (value > 1.0f)
    {
        *(int32*)(p + 0x328) += 1;
        *(float*)(p + 0x32c) = value - 1.0f;
    }
}
