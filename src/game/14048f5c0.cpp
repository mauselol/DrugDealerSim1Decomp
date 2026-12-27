// address: 0x14048f5c0
// name: UDayConditionsLogger_UE::StartCommitSession
#include "types/UDayConditionsLogger_UE.h"

void UDayConditionsLogger_UE::StartCommitSession(float startTime)
{
    if (startTime >= 0.0f)
        startCommitVal = 0.0f;
    commitingMode = true;
    lastWriteIndex = -1;
    firstCommitIndex = -1;
}
