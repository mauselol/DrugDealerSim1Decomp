// address: 0x140495e10
// name: ATimeProfile::dayFloatResult
// uses: ATimeProfile::NormalizeTime = 0x1404999d0
#include "types/ATimeProfile.h"

float ATimeProfile::dayFloatResult()
{
    NormalizeTime();
    return (float)(iDay + (double)iHour * (1.0 / 24.0) + (double)iMinute * (1.0 / 24.0 / 60.0) + (double)iSec * (1.0 / 24.0 / 60.0 / 60.0));
}
