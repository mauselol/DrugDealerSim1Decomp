// address: 0x140485570
// name: ATriggeredDrugEffect::PureEffectInit
// uses: ATriggeredDrugEffect::ValidatePTRS = 0x140494d40
// uses: ATriggeredDrugEffect::OnPureEffectInit = 0x1404ace10
#include "types/ATriggeredDrugEffect.h"
#include "types/ASubstancesAndEffects.h"

void ATriggeredDrugEffect::PureEffectInit()
{
    if (!rootHandler)
        ValidatePTRS();

    EffectStartRootTime = rootHandler->selfTimer;
    InnerEffectTimer = 0.0f;
    tickTime = 0.0f;
    framesPassed = 0;
    nonCalcFramesCount = 0;
    isWorking = true;
    DrugSessionRun = true;
    OnPureEffectInit();
}
