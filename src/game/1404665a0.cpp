// address: 0x1404665a0
// name: Unknown_1404665a0
// uses: FMemory_Malloc = 0x1404f6660
#include "core.h"

void* FMemory_Malloc(uint64 count, uint32 alignment);

void* Unknown_1404665a0(uint64 count)
{
    return FMemory_Malloc(count, 0);
}
