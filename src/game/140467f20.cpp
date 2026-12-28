// address: 0x140467f20
// name: Unknown_140467f20
// uses: Unknown_1404660f0 = 0x1404660f0
// uses: FMemoryFree = 0x1404ec100
#include "core.h"

// functions.csv and show give no name, and nothing shows which class this belongs
// to, so it keeps an honest Unknown_ address name (the user asked for that).
void Unknown_1404660f0(void* ptr);
void FMemoryFree(void* ptr);

// Calls a cleanup routine on the object, then frees it if bit 0 of the flag is
// set, and returns the pointer (guess: a scalar deleting destructor).
void* Unknown_140467f20(void* ptr, uint32 freeIt)
{
    Unknown_1404660f0(ptr);
    if (freeIt & 1u)
    {
        FMemoryFree(ptr);
    }
    return ptr;
}
