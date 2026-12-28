// address: 0x1404665a0
// name: AllocateMemory_1404665a0
// our name, not the game's: wraps FMemory_Malloc(count, 0), paired with FreeMemory_1404665b0 and
// used by Z_Construct_* object constructors
// uses: FMemory_Malloc = 0x1404f6660
#include "core.h"

void* FMemory_Malloc(uint64 count, uint32 alignment);

void* AllocateMemory_1404665a0(uint64 count)
{
    return FMemory_Malloc(count, 0);
}
