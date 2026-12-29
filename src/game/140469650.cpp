// address: 0x140469650
// name: ACepSaveTester_BeginPlay
// uses: Unknown_141178e40 = 0x141178e40
#include "core.h"

void Unknown_141178e40(void* context);

void ACepSaveTester_BeginPlay(void* context)
{
    Unknown_141178e40(context);
    *(int32*)(static_cast<uint8*>(context) + 0x328) = 0;
    *(int32*)(static_cast<uint8*>(context) + 0x32c) = 0;
}
