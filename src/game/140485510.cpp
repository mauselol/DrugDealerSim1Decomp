// address: 0x140485510
// name: ATriggeredDrugEffect::PureEffectEnd
// uses: ATriggeredDrugEffect::ValidatePTRS = 0x140494d40
// uses: ATriggeredDrugEffect::OnPureEffectEnd = 0x1404acae0
#include "types/ATriggeredDrugEffect.h"
#include "types/ASubstancesAndEffects.h"

void ATriggeredDrugEffect::PureEffectEnd()
{
    if (!rootHandler)
        ValidatePTRS();

    EffectEndRootTime = rootHandler->selfTimer;
    EffectEndInnerTime = InnerEffectTimer;
    OnPureEffectEnd();
    isWorking = false;
    DrugSessionRun = false;
}
