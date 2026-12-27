// address: 0x140483110
// name: ASubstancesAndEffects::NoticeDrugTook
// uses: AHumanoidActor::NoticeDrugTook = 0x1404828f0
#include "types/ASubstancesAndEffects.h"
#include "types/AActiveSubstance.h"
#include "types/ATriggeredDrugEffect.h"
#include "types/AHumanoidActor.h"

void ASubstancesAndEffects::NoticeDrugTook(ATriggeredDrugEffect* effect, AActiveSubstance* substance, float mass)
{
    HealthObject->NoticeDrugTook(effect, substance, mass);
}
