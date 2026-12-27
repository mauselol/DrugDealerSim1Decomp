// address: 0x140483730
// name: ATriggeredDrugEffect::NoticeEffectEnd
#include "types/ATriggeredDrugEffect.h"

void ATriggeredDrugEffect::NoticeEffectEnd(float time)
{
    LastTriggeredEndTime = time;
    isWorking = false;
}
