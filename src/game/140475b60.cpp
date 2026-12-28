// address: 0x140475b60
// name: ATS_TunnelEntrence::GetAvailableDestinations
#include "types/ATS_TunnelEntrence.h"

TArray<ATS_TunnelEntrence*> ATS_TunnelEntrence::GetAvailableDestinations()
{
    TArray<ATS_TunnelEntrence*> result;
    result.Data = 0;
    result.Num = 0;
    result.Max = 0;
    return result;
}
