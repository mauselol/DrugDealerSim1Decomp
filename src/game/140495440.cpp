// address: 0x140495440
// name: ATimeProfile::addSeconds
// uses: ATimeProfile::NormalizeTime = 0x1404999d0
#include "types/ATimeProfile.h"

void ATimeProfile::addSeconds(float seconds)
{
    iSec += seconds;
    NormalizeTime();
}
