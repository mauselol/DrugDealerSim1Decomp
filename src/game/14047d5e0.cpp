// address: 0x14047d5e0
// name: UNextSingleton::IsGridOperational
#include "types/UNextSingleton.h"

bool UNextSingleton::IsGridOperational()
{
    if (!gridReady)
        return false;

    const uint8* state = (const uint8*)&loadState_090;
    if (!state[0])
        return false;
    if (!state[1])
        return false;
    if (!state[2])
        return false;
    return state[3] != 0;
}
