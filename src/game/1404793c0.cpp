// address: 0x1404793c0
// name: Unknown_1404793c0
// Reads the int32 at 0x5a4, where ATS_Manager has DEARaidSeekBaseDeep, but no caller shows that it is that class.
#include "core.h"

int32 Unknown_1404793c0(void* obj)
{
    return *(int32*)((uint8*)obj + 0x5a4);
}
