// address: 0x14047c730
// name: ATriggeredDrugEffect::InitInnerClass
#include "types/ATriggeredDrugEffect.h"

void ATriggeredDrugEffect::InitInnerClass()
{
    LastTriggeredEndTime = cooldownTime * -1.1f;
    hasTriggered = false;
    LastTriggeredTime = 0.0f;
    isWorking = false;
    TakeTriggered = false;
    AddictionTriggered = false;
    ToleranceTriggered = false;
    substanceIndexTriggering = 0;
    DrugSessionRun = false;
    tickTime = 0.0f;
    framesPassed = 0;
    nonCalcFramesCount = 0;
    framesOffset = 0;
    EffectStartInnerTime = 0.0f;
    EffectEndInnerTime = 0.0f;
    EffectStartRootTime = 0.0f;
    EffectEndRootTime = 0.0f;
}
