// address: 0x1404764b0
// name: Unknown_1404764b0
// uses: Unknown_1404764d0 = 0x1404764d0
#include "types/ATS_Manager.h"

// Called from ATS_Manager context (rcx == this), but the function does not read `this`;
// it only forwards both pointers to Unknown_1404764d0 and returns the second argument.
// Kept as Unknown_1404764b0 because no name or meaningful purpose can be determined.
void* Unknown_1404764d0(ATS_Manager*, void*);

void* Unknown_1404764b0(ATS_Manager* a1, void* a2)
{
    Unknown_1404764d0(a1, a2);
    return a2;
}
