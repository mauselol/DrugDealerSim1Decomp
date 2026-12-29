// address: 0x14046e7c0
// name: ATriggeredDrugEffect::CheckTrigger
// attempt: 272 of 4760 bytes right, 612 of 1155 instructions match
// uses: AHumanoidActor::GetAddictionDataFactor = 0x1404754d0
// uses: AHumanoidActor::GetToleranceDataFactor = 0x140479d40
// uses: FMemory_Malloc = 0x1404f6660
#include "types/ATriggeredDrugEffect.h"
#include "types/AHumanoidActor.h"
#include "types/UEB_BodyHealth.h"
#include "types/UEB_Spirit.h"
#include "types/UEB_Perception.h"
#include "types/UEB_BrainFunctions.h"
#include "types/UEB_Physical.h"
#include "methods/AHumanoidActor.h"

extern "C" void* FMemory_Malloc(uint64 count, uint32 alignment);

struct FTriggerCheckState
{
    bool bIsTriggering;
    bool bCanTriggerAlone;
    bool bActivateWhenAll;
    bool bCheckAsEqualAndLess;
    int32 PassedCount;
    bool bFailed;
};

static inline FTriggerCheckState* AllocTriggerState()
{
    FTriggerCheckState* raw = static_cast<FTriggerCheckState*>(FMemory_Malloc(sizeof(FTriggerCheckState), 0));
    FTriggerCheckState* state = nullptr;
    if (raw)
    {
        raw->bIsTriggering = false;
        raw->bCanTriggerAlone = false;
        raw->bActivateWhenAll = false;
        raw->bCheckAsEqualAndLess = false;
        raw->PassedCount = 0;
        raw->bFailed = false;
        state = raw;
    }
    return state;
}

static inline void CheckTriggerField(FTriggerCheckState*& statePtr, bool flag, float cur, float thresh)
{
    FTriggerCheckState* state = statePtr;
    if (state->bActivateWhenAll == true || flag == true)
    {
        bool failed = false;
        if (state->bCheckAsEqualAndLess == true)
        {
            if (cur <= thresh)
                state->PassedCount++;
            else
                failed = true;
        }
        else
        {
            if (cur >= thresh)
                state->PassedCount++;
            else
                failed = true;
        }
        if (failed)
            state->bFailed = true;
    }
}

bool ATriggeredDrugEffect::CheckTrigger(AHumanoidActor* healthObject, float time)
{
    if (!continousEffect)
    {
        if (isWorking == true)
            return false;
        wutDeb = LastTriggeredEndTime + cooldownTime;
        if (wutDeb > time)
            return false;
    }
    else
    {
        wutDeb = LastTriggeredEndTime + cooldownTime;
    }
    wutDeb += 1.0f;

    bool anyAloneTriggered = false;
    bool anyActive = false;
    bool anyFailed = false;
    int32 targetIdx = substanceIndexTriggering;
    if (targetIdx <= 0)
        targetIdx = substanceIndex;

    if (ETA_IsTriggering != true)
    {
        AddictionTriggered = false;
    }
    else
    {
        anyActive = true;
        if (ETA_CheckAsEqualAndLess == true)
        {
            bool passed = (ETA_ActivateValue >= healthObject->GetAddictionDataFactor(targetIdx, time));
            if (!passed)
                anyFailed = true;
            if (passed == true)
            {
                if (ETA_CanTriggerAlone == true)
                    anyAloneTriggered = true;
                AddictionTriggered = true;
            }
            else
            {
                AddictionTriggered = false;
            }
        }
        else
        {
            if (healthObject->GetAddictionDataFactor(targetIdx, time) > ETA_ActivateValue)
            {
                if (ETA_CanTriggerAlone == true)
                    anyAloneTriggered = true;
                AddictionTriggered = true;
            }
            else
            {
                anyFailed = true;
                AddictionTriggered = false;
            }
        }
    }

    if (ETT_IsTriggering == true)
    {
        anyActive = true;
        if (ETT_CheckAsEqualAndLess == true)
        {
            bool passed = (ETT_ActivateValue >= healthObject->GetToleranceDataFactor(targetIdx, time));
            if (!passed)
                anyFailed = true;
            if (passed == true)
            {
                if (ETT_CanTriggerAlone == true)
                    anyAloneTriggered = true;
                ToleranceTriggered = true;
            }
            else
            {
                ToleranceTriggered = false;
            }
        }
        else
        {
            if (healthObject->GetToleranceDataFactor(targetIdx, time) > ETT_ActivateValue)
            {
                if (ETT_CanTriggerAlone == true)
                    anyAloneTriggered = true;
                ToleranceTriggered = true;
            }
            else
            {
                anyFailed = true;
                ToleranceTriggered = false;
            }
        }
    }
    else
    {
        ToleranceTriggered = false;
    }

    FTriggerCheckState** states = reinterpret_cast<FTriggerCheckState**>(unknown_3c0);

    if (HB_IsTriggering == true)
    {
        FTriggerCheckState* state = AllocTriggerState();
        states[0] = state;
        state->bIsTriggering = HB_IsTriggering;
        state->bCanTriggerAlone = HB_CanTriggerAlone;
        state->bActivateWhenAll = HB_ActivateWhenAll;
        state->bCheckAsEqualAndLess = HB_CheckAsEqualAndLess;
        state->PassedCount = 0;
        state->bFailed = false;

        CheckTriggerField(states[0], HBC_nervousSystem, healthObject->bodyHealth->nervousSystem, BodyHealthTriggerValues->nervousSystem);
        CheckTriggerField(states[0], HBC_digestiveSystem, healthObject->bodyHealth->digestiveSystem, BodyHealthTriggerValues->digestiveSystem);
        CheckTriggerField(states[0], HBC_urinaryTract, healthObject->bodyHealth->urinaryTract, BodyHealthTriggerValues->urinaryTract);
        CheckTriggerField(states[0], HBC_liver, healthObject->bodyHealth->liver, BodyHealthTriggerValues->liver);
        CheckTriggerField(states[0], HBC_kidneys, healthObject->bodyHealth->kidneys, BodyHealthTriggerValues->kidneys);
        CheckTriggerField(states[0], HBC_circulatory, healthObject->bodyHealth->circulatory, BodyHealthTriggerValues->circulatory);
        CheckTriggerField(states[0], HBC_respiratory, healthObject->bodyHealth->respiratory, BodyHealthTriggerValues->respiratory);
        CheckTriggerField(states[0], HBC_heart, healthObject->bodyHealth->heart, BodyHealthTriggerValues->heart);

        anyActive = true;
        if (states[0]->bFailed == true)
            anyFailed = true;
        else if (states[0]->bCanTriggerAlone == true)
            anyAloneTriggered = true;
    }

    if (Spirit_IsTriggering == true)
    {
        FTriggerCheckState* state = AllocTriggerState();
        states[1] = state;
        state->bIsTriggering = Spirit_IsTriggering;
        state->bCanTriggerAlone = Spirit_CanTriggerAlone;
        state->bActivateWhenAll = Spirit_ActivateWhenAll;
        state->bCheckAsEqualAndLess = Spirit_CheckAsEqualAndLess;
        state->PassedCount = 0;
        state->bFailed = false;

        CheckTriggerField(states[1], SC_Afraid, healthObject->spiritAttitude->Afraid, SpiritTriggerValues->Afraid);
        CheckTriggerField(states[1], SC_Agrresive, healthObject->spiritAttitude->Agrresive, SpiritTriggerValues->Agrresive);
        CheckTriggerField(states[1], SC_Sad, healthObject->spiritAttitude->Sad, SpiritTriggerValues->Sad);
        CheckTriggerField(states[1], SC_Happy, healthObject->spiritAttitude->Happy, SpiritTriggerValues->Happy);
        CheckTriggerField(states[1], SC_Calm, healthObject->spiritAttitude->Calm, SpiritTriggerValues->Calm);
        CheckTriggerField(states[1], SC_Enraged, healthObject->spiritAttitude->Enraged, SpiritTriggerValues->Enraged);

        anyActive = true;
        if (states[1]->bFailed == true)
            anyFailed = true;
        else if (states[1]->bCanTriggerAlone == true)
            anyAloneTriggered = true;
    }

    if (Per_IsTriggering == true)
    {
        FTriggerCheckState* state = AllocTriggerState();
        states[2] = state;
        state->bIsTriggering = Per_IsTriggering;
        state->bCanTriggerAlone = Per_CanTriggerAlone;
        state->bActivateWhenAll = Per_ActivateWhenAll;
        state->bCheckAsEqualAndLess = Per_CheckAsEqualAndLess;
        state->PassedCount = 0;
        state->bFailed = false;

        CheckTriggerField(states[2], PRC_SoundHal, healthObject->Perception->soundHal, PerceptionTriggerValues->soundHal);
        CheckTriggerField(states[2], PRC_VoiceHal, healthObject->Perception->VoiceHal, PerceptionTriggerValues->VoiceHal);
        CheckTriggerField(states[2], PRC_Scotomas, healthObject->Perception->Scotomas, PerceptionTriggerValues->Scotomas);
        CheckTriggerField(states[2], PRC_ColorTrans, healthObject->Perception->ColorTrans, PerceptionTriggerValues->ColorTrans);
        CheckTriggerField(states[2], PRC_SizeTrans, healthObject->Perception->SizeTrans, PerceptionTriggerValues->SizeTrans);
        CheckTriggerField(states[2], PRC_Contours, healthObject->Perception->Contours, PerceptionTriggerValues->Contours);
        CheckTriggerField(states[2], PRC_ImgCreation, healthObject->Perception->ImgCreation, PerceptionTriggerValues->ImgCreation);
        CheckTriggerField(states[2], PRC_SelfHearthHear, healthObject->Perception->SelfHearthHear, PerceptionTriggerValues->SelfHearthHear);
        CheckTriggerField(states[2], PRC_TimeMultiplier, healthObject->Perception->TimeMultiplier, PerceptionTriggerValues->TimeMultiplier);
        CheckTriggerField(states[2], PRC_FOVMultiplier, healthObject->Perception->FOVMultiplier, PerceptionTriggerValues->FOVMultiplier);
        CheckTriggerField(states[2], PRC_THC, healthObject->Perception->THC, PerceptionTriggerValues->THC);
        CheckTriggerField(states[2], PRC_THCSativa, healthObject->Perception->THCSativa, PerceptionTriggerValues->THCSativa);
        CheckTriggerField(states[2], PRC_Amfetamina, healthObject->Perception->Amfetamina, PerceptionTriggerValues->Amfetamina);
        CheckTriggerField(states[2], PRC_Metaamfetamina, healthObject->Perception->Metaamfetamina, PerceptionTriggerValues->Metaamfetamina);
        CheckTriggerField(states[2], PRC_MDMA, healthObject->Perception->MDMA, PerceptionTriggerValues->MDMA);
        CheckTriggerField(states[2], PRC_Ergolina, healthObject->Perception->Ergolina, PerceptionTriggerValues->Ergolina);
        CheckTriggerField(states[2], PRC_Tryptamina, healthObject->Perception->Tryptamina, PerceptionTriggerValues->Tryptamina);
        CheckTriggerField(states[2], PRC_Psylocybina, healthObject->Perception->Psylocybina, PerceptionTriggerValues->Psylocybina);
        CheckTriggerField(states[2], PRC_Alkaloid, healthObject->Perception->Alkaloid, PerceptionTriggerValues->Alkaloid);
        CheckTriggerField(states[2], PRC_Diamorfina, healthObject->Perception->Diamorfina, PerceptionTriggerValues->Diamorfina);
        CheckTriggerField(states[2], PRC_Piperydyna, healthObject->Perception->Piperydyna, PerceptionTriggerValues->Piperydyna);

        anyActive = true;
        if (states[2]->bFailed == true)
            anyFailed = true;
        else if (states[2]->bCanTriggerAlone == true)
            anyAloneTriggered = true;
    }

    if (BFuncs_IsTriggering == true)
    {
        FTriggerCheckState* state = AllocTriggerState();
        states[3] = state;
        state->bIsTriggering = BFuncs_IsTriggering;
        state->bCanTriggerAlone = BFuncs_CanTriggerAlone;
        state->bActivateWhenAll = BFuncs_ActivateWhenAll;
        state->bCheckAsEqualAndLess = BFuncs_CheckAsEqualAndLess;
        state->PassedCount = 0;
        state->bFailed = false;

        CheckTriggerField(states[3], BFC_Mathematics, healthObject->brainFuncs->Mathematics, BrainFuncsTriggerValues->Mathematics);
        CheckTriggerField(states[3], BFC_Navigation, healthObject->brainFuncs->Navigation, BrainFuncsTriggerValues->Navigation);
        CheckTriggerField(states[3], BFC_Observation, healthObject->brainFuncs->Observation, BrainFuncsTriggerValues->Observation);
        CheckTriggerField(states[3], BFC_Communication, healthObject->brainFuncs->Communication, BrainFuncsTriggerValues->Communication);

        anyActive = true;
        if (states[3]->bFailed == true)
            anyFailed = true;
        else if (states[3]->bCanTriggerAlone == true)
            anyAloneTriggered = true;
    }

    if (Phys_IsTriggering == true)
    {
        FTriggerCheckState* state = AllocTriggerState();
        states[4] = state;
        state->bIsTriggering = Phys_IsTriggering;
        state->bCanTriggerAlone = Phys_CanTriggerAlone;
        state->bActivateWhenAll = Phys_ActivateWhenAll;
        state->bCheckAsEqualAndLess = Phys_CheckAsEqualAndLess;
        state->PassedCount = 0;
        state->bFailed = false;

        CheckTriggerField(states[4], PHC_MovementSpeed, healthObject->physcials->MovementSpeed, PhysicalTriggerValues->MovementSpeed);
        CheckTriggerField(states[4], PHC_StaminaMultiplier, healthObject->physcials->staminaMultiplier, PhysicalTriggerValues->staminaMultiplier);
        CheckTriggerField(states[4], PHC_MovementCoordination, healthObject->physcials->MovementCoordination, PhysicalTriggerValues->MovementCoordination);
        CheckTriggerField(states[4], PHC_IrisDisfunction, healthObject->physcials->IrisDisfunction, PhysicalTriggerValues->IrisDisfunction);
        CheckTriggerField(states[4], PHC_Seizures, healthObject->physcials->Seizures, PhysicalTriggerValues->Seizures);

        anyActive = true;
        if (states[4]->bFailed == true)
            anyFailed = true;
        else if (states[4]->bCanTriggerAlone == true)
            anyAloneTriggered = true;
    }

    if (!anyActive)
        return true;
    if (anyAloneTriggered)
        return true;
    if (anyFailed == true)
        return false;
    return true;
}
