// address: 0x140469670
// name: ACepWeatherProfile::BeginPlay
// Name is a guess: it starts with the Super-style call Unknown_141178e40(this), like other BeginPlay
// overrides, then conditionally tail-calls ACepWeatherProfile::init when not yet inited.
// uses: Unknown_141178e40 = 0x141178e40
// uses: ACepWeatherProfile::init = 0x140495fd0
#include "types/ACepWeatherProfile.h"

void Unknown_141178e40(void* self);

void ACepWeatherProfile::BeginPlay()
{
    Unknown_141178e40(this);
    if (inited == 0 && rootHandler != 0)
        return init();
}
