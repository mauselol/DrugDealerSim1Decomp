// address: 0x140468150
// name: Unknown_140468150
// uses: Unknown_14072e540 = 0x14072e540
// uses: FMemoryFree = 0x1404ec100
#include "core.h"

// functions.csv and show give no name, and nothing shows which class this belongs
// to, so it keeps an honest Unknown_ address name (the user asked for that).
void Unknown_14072e540(void* ptr);
void FMemoryFree(void* ptr);

// Calls a cleanup routine on the object, then frees it if bit 0 of the flag is
// set, and returns the pointer (guess: a scalar deleting destructor).
void* Unknown_140468150(void* ptr, uint32 freeIt)
{
    Unknown_14072e540(ptr);
    if (freeIt & 1u)
    {
        FMemoryFree(ptr);
    }
    return ptr;
}
