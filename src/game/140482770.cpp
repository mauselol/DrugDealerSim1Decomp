// address: 0x140482770
// name: ATS_TunnelEntrence::NeedStartManage
#include "types/ATS_TunnelEntrence.h"

bool ATS_TunnelEntrence::NeedStartManage()
{
    if (!UserTunnel)
        return false;
    return !StartGameManaged;
}
