// address: 0x140495e10
// name: ATimeProfile::dayFloatResult
// uses: ATimeProfile::NormalizeTime = 0x1404999d0
#include "types/ATimeProfile.h"

float ATimeProfile::dayFloatResult()
{
    NormalizeTime();
    double days = iDay;
    days += iHour * (1.0 / 24.0);
    days += iMinute * (1.0 / 24.0 / 60.0);
    days += iSec * (1.0 / 24.0 / 60.0 / 60.0);
    return (float)days;
}
