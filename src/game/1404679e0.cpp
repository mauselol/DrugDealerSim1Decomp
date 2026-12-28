// address: 0x1404679e0
// name: Unknown_0x1404679e0
// this-adjusting thunk: subtracts 0x28 from `this` and tail-calls 0x140468180, which returns its `this`.
// This is the only code in this file.
// uses: Unknown_140468180 = 0x140468180
#include "core.h"

void* Unknown_140468180(void* ptr, uint32 freeIt);

void* Unknown_0x1404679e0(char* obj, uint32 freeIt)
{
    char*& ref = obj;
    ref -= 0x28;
    return Unknown_140468180((void*)ref, freeIt);
}
