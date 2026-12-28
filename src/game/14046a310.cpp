// address: 0x14046a310
// name: AWorldTimeAndConditions::BeginPlay
// Name is a guess: it calls Unknown_141178e40(this) first, the same Super-style call other BeginPlay overrides
// start with, then AWorldTimeAndConditions::Init and finally tail-calls AWorldTimeAndConditions::Calc.
// uses: Unknown_141178e40 = 0x141178e40
// uses: AWorldTimeAndConditions::Init = 0x14047b400
// uses: AWorldTimeAndConditions::Calc = 0x14046a7b0
#include "types/AWorldTimeAndConditions.h"

void Unknown_141178e40(void* self);

void AWorldTimeAndConditions::BeginPlay()
{
    Unknown_141178e40(this);
    Init();
    Calc();
}
