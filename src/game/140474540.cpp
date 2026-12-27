// address: 0x140474540
// name: ASubstancesAndEffects::DoBasicEffectTick
// uses: ATriggeredDrugEffect::EffectTick = 0x1404acaa0
#include "types/ASubstancesAndEffects.h"
#include "types/ATriggeredDrugEffect.h"

void ASubstancesAndEffects::DoBasicEffectTick(ATriggeredDrugEffect*& effect, float deltaTime)
{
    effect->InnerEffectTimer += deltaTime;
    effect->tickTime += deltaTime;
    effect->framesPassed++;
    effect->nonCalcFramesCount++;
    if (!(effect->minTimeSkip > 0.0f && effect->minCalcFramesSkip > 1) && effect->framesPassed > 1 &&
        effect->minTimeSkip > effect->tickTime && effect->nonCalcFramesCount < effect->minCalcFramesSkip)
    {
        return;
    }
    effect->EffectTick(effect->tickTime);
    effect->tickTime = 0.0f;
    effect->nonCalcFramesCount = 0;
}
