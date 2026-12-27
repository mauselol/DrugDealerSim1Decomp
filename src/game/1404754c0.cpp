// address: 0x1404754c0
// name: AHumanoidActor::GetTestInt
#include "types/AHumanoidActor.h"

// The linker shares this code between several getters (GetTestInt, getCount, GetActorIndex).
int32 AHumanoidActor::GetTestInt()
{
    return testInt;
}
