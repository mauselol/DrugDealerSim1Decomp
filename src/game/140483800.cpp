// address: 0x140483800
// name: UNextSingleton::OptSystemOperational
#include "types/UNextSingleton.h"

bool UNextSingleton::OptSystemOperational()
{
    if (loadFlag_0a8)
        return loadFlag_0a9 != false;
    return false;
}
