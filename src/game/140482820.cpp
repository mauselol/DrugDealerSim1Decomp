// address: 0x140482820
// name: AWorldTimeAndConditions::NoticeCalcPhaseDone
#include "types/AWorldTimeAndConditions.h"

void AWorldTimeAndConditions::NoticeCalcPhaseDone()
{
    ++calcPhase;
    calcPhasePendingA = 0;
    calcPhasePendingB = 0;
}
