// address: 0x14048de90
// name: ATS_TunnelEntrence::SetManagerIndex
#include "types/ATS_TunnelEntrence.h"

void ATS_TunnelEntrence::SetManagerIndex(int32 index)
{
    StartGameManaged = true;
    ManagerIndex = index;
}
