// address: 0x1404699d0
// name: Unknown_1404699d0
// uses: Unknown_141178e40 = 0x141178e40
// uses: ASubstancesAndEffects::ClassInit = 0x140470690
#include "types/ASubstancesAndEffects.h"

// Runs an engine init on the object, then hands off to ASubstancesAndEffects::ClassInit.
// Kept as Unknown_1404699d0: no name is known and no caller clarifies its purpose beyond
// delegating to ClassInit.
void Unknown_141178e40(ASubstancesAndEffects* a1);

void Unknown_1404699d0(ASubstancesAndEffects* a1)
{
    Unknown_141178e40(a1);
    a1->ClassInit();
}
