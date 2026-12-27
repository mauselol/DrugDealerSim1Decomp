// address: 0x140469290
// name: AWorldTimeAndConditions::AddTime
// uses: ATimeProfile::NormalizeTime = 0x1404999d0
#include "types/AWorldTimeAndConditions.h"
#include "types/ATimeProfile.h"

void AWorldTimeAndConditions::AddTime(float hours, float minutes)
{
    if (hours > 0.0f) {
        ATimeProfile* tp = timeProfileInstance;
        tp->iMinute += (int32)(hours * 60.0f);
        tp->NormalizeTime();
    }
    if (minutes > 0.0f) {
        ATimeProfile* tp = timeProfileInstance;
        tp->iMinute += (int32)minutes;
        tp->NormalizeTime();
    }
}
