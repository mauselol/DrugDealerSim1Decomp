// address: 0x140495430
// name: ATimeProfile::addMinutes
// uses: ATimeProfile::NormalizeTime = 0x1404999d0
#include "types/ATimeProfile.h"

void ATimeProfile::addMinutes(int32 minutes)
{
    iMinute += minutes;
    NormalizeTime();
}