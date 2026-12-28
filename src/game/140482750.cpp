// address: 0x140482750
// name: UNextSingleton::NPCSystemOperational
#include "types/UNextSingleton.h"

bool UNextSingleton::NPCSystemOperational()
{
    if (loadFlag_0aa)
        return loadFlag_0a9 != false;
    return false;
}
