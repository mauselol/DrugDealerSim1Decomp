// address: 0x1404699b0
// name: AShiroActor_BeginPlay
// uses: Unknown_141178e40 = 0x141178e40
#include "core.h"

void Unknown_141178e40(void* context);

void AShiroActor_BeginPlay(void* context)
{
    Unknown_141178e40(context);
    *(uint32*)(static_cast<uint8*>(context) + 0x328) = 1;
}
