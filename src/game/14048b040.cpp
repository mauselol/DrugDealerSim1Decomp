// address: 0x14048b040
// name: ATS_Manager::ReserveAndGetNextActorIndex
#include "types/ATS_Manager.h"

int32 ATS_Manager::ReserveAndGetNextActorIndex()
{
    return NextIndexGen++;
}
