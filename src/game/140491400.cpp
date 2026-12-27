// address: 0x140491400
// name: UNextSingleton::TestCallFunction
#include "types/UNextSingleton.h"

void UNextSingleton::TestCallFunction()
{
    callCount++;
    if (callCount >= 10000)
        callCount = 0;
}
