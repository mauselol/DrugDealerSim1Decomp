// address: 0x140495f70
// name: ATimeProfile::getIntTimeData
#include "types/ATimeProfile.h"

int32 ATimeProfile::getIntTimeData(int32 part)
{
    if (part == 0)
        return iDay;
    if (part == 1)
        return iHour;
    if (part == 2)
        return iMinute;
    if (part == 3)
        return (int32)iSec;
    return -1;
}
