// address: 0x140468180
// name: Unknown_140468180
// uses: Unknown_1402b2930 = 0x1402b2930
// uses: FMemoryFree = 0x1404ec100
#include "core.h"

// functions.csv and show give no name, and nothing shows which class this belongs
// to, so it keeps an honest Unknown_ address name (the user asked for that).
void Unknown_1402b2930(void* ptr);
void FMemoryFree(void* ptr);

// Calls a cleanup routine on the object, then frees it if bit 0 of the flag is
// set, and returns the pointer (guess: a scalar deleting destructor).
void* Unknown_140468180(void* ptr, uint32 freeIt)
{
    Unknown_1402b2930(ptr);
    if (freeIt & 1u)
    {
        FMemoryFree(ptr);
    }
    return ptr;
}
