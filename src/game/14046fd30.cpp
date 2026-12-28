// address: 0x14046fd30
// name: ClampPerceptionValues
#include "types/UEB_Perception.h"
#include "types/ASubstancesAndEffects.h"
#include "types/USDB_BodyHealthComp.h"

void ClampPerceptionValues(UEB_Perception** target, ASubstancesAndEffects* sae)
{
    if (sae->MinValues->Perception->soundHal > (*target)->soundHal)
        (*target)->soundHal = sae->MinValues->Perception->soundHal;
    if (sae->MaxValues->Perception->soundHal < (*target)->soundHal)
        (*target)->soundHal = sae->MaxValues->Perception->soundHal;

    if (sae->MinValues->Perception->VoiceHal > (*target)->VoiceHal)
        (*target)->VoiceHal = sae->MinValues->Perception->VoiceHal;
    if (sae->MaxValues->Perception->VoiceHal < (*target)->VoiceHal)
        (*target)->VoiceHal = sae->MaxValues->Perception->VoiceHal;

    if (sae->MinValues->Perception->Scotomas > (*target)->Scotomas)
        (*target)->Scotomas = sae->MinValues->Perception->Scotomas;
    if (sae->MaxValues->Perception->Scotomas < (*target)->Scotomas)
        (*target)->Scotomas = sae->MaxValues->Perception->Scotomas;

    if (sae->MinValues->Perception->ColorTrans > (*target)->ColorTrans)
        (*target)->ColorTrans = sae->MinValues->Perception->ColorTrans;
    if (sae->MaxValues->Perception->ColorTrans < (*target)->ColorTrans)
        (*target)->ColorTrans = sae->MaxValues->Perception->ColorTrans;

    if (sae->MinValues->Perception->SizeTrans > (*target)->SizeTrans)
        (*target)->SizeTrans = sae->MinValues->Perception->SizeTrans;
    if (sae->MaxValues->Perception->SizeTrans < (*target)->SizeTrans)
        (*target)->SizeTrans = sae->MaxValues->Perception->SizeTrans;

    if (sae->MinValues->Perception->Contours > (*target)->Contours)
        (*target)->Contours = sae->MinValues->Perception->Contours;
    if (sae->MaxValues->Perception->Contours < (*target)->Contours)
        (*target)->Contours = sae->MaxValues->Perception->Contours;

    if (sae->MinValues->Perception->ImgCreation > (*target)->ImgCreation)
        (*target)->ImgCreation = sae->MinValues->Perception->ImgCreation;
    if (sae->MaxValues->Perception->ImgCreation < (*target)->ImgCreation)
        (*target)->ImgCreation = sae->MaxValues->Perception->ImgCreation;

    if (sae->MinValues->Perception->SelfHearthHear > (*target)->SelfHearthHear)
        (*target)->SelfHearthHear = sae->MinValues->Perception->SelfHearthHear;
    if (sae->MaxValues->Perception->SelfHearthHear < (*target)->SelfHearthHear)
        (*target)->SelfHearthHear = sae->MaxValues->Perception->SelfHearthHear;

    if (sae->MinValues->Perception->TimeMultiplier > (*target)->TimeMultiplier)
        (*target)->TimeMultiplier = sae->MinValues->Perception->TimeMultiplier;
    if (sae->MaxValues->Perception->TimeMultiplier < (*target)->TimeMultiplier)
        (*target)->TimeMultiplier = sae->MaxValues->Perception->TimeMultiplier;

    if (sae->MinValues->Perception->FOVMultiplier > (*target)->FOVMultiplier)
        (*target)->FOVMultiplier = sae->MinValues->Perception->FOVMultiplier;
    if (sae->MaxValues->Perception->FOVMultiplier < (*target)->FOVMultiplier)
        (*target)->FOVMultiplier = sae->MaxValues->Perception->FOVMultiplier;

    if (sae->MinValues->Perception->THC > (*target)->THC)
        (*target)->THC = sae->MinValues->Perception->THC;
    if (sae->MaxValues->Perception->THC < (*target)->THC)
        (*target)->THC = sae->MaxValues->Perception->THC;

    if (sae->MinValues->Perception->THCSativa > (*target)->THCSativa)
        (*target)->THCSativa = sae->MinValues->Perception->THCSativa;
    if (sae->MaxValues->Perception->THCSativa < (*target)->THCSativa)
        (*target)->THCSativa = sae->MaxValues->Perception->THCSativa;

    if (sae->MinValues->Perception->Amfetamina > (*target)->Amfetamina)
        (*target)->Amfetamina = sae->MinValues->Perception->Amfetamina;
    if (sae->MaxValues->Perception->Amfetamina < (*target)->Amfetamina)
        (*target)->Amfetamina = sae->MaxValues->Perception->Amfetamina;

    if (sae->MinValues->Perception->Metaamfetamina > (*target)->Metaamfetamina)
        (*target)->Metaamfetamina = sae->MinValues->Perception->Metaamfetamina;
    if (sae->MaxValues->Perception->Metaamfetamina < (*target)->Metaamfetamina)
        (*target)->Metaamfetamina = sae->MaxValues->Perception->Metaamfetamina;

    if (sae->MinValues->Perception->MDMA > (*target)->MDMA)
        (*target)->MDMA = sae->MinValues->Perception->MDMA;
    if (sae->MaxValues->Perception->MDMA < (*target)->MDMA)
        (*target)->MDMA = sae->MaxValues->Perception->MDMA;

    if (sae->MinValues->Perception->Ergolina > (*target)->Ergolina)
        (*target)->Ergolina = sae->MinValues->Perception->Ergolina;
    if (sae->MaxValues->Perception->Ergolina < (*target)->Ergolina)
        (*target)->Ergolina = sae->MaxValues->Perception->Ergolina;

    if (sae->MinValues->Perception->Tryptamina > (*target)->Tryptamina)
        (*target)->Tryptamina = sae->MinValues->Perception->Tryptamina;
    if (sae->MaxValues->Perception->Tryptamina < (*target)->Tryptamina)
        (*target)->Tryptamina = sae->MaxValues->Perception->Tryptamina;

    if (sae->MinValues->Perception->Psylocybina > (*target)->Psylocybina)
        (*target)->Psylocybina = sae->MinValues->Perception->Psylocybina;
    if (sae->MaxValues->Perception->Psylocybina < (*target)->Psylocybina)
        (*target)->Psylocybina = sae->MaxValues->Perception->Psylocybina;

    if (sae->MinValues->Perception->Alkaloid > (*target)->Alkaloid)
        (*target)->Alkaloid = sae->MinValues->Perception->Alkaloid;
    if (sae->MaxValues->Perception->Alkaloid < (*target)->Alkaloid)
        (*target)->Alkaloid = sae->MaxValues->Perception->Alkaloid;

    if (sae->MinValues->Perception->Diamorfina > (*target)->Diamorfina)
        (*target)->Diamorfina = sae->MinValues->Perception->Diamorfina;
    if (sae->MaxValues->Perception->Diamorfina < (*target)->Diamorfina)
        (*target)->Diamorfina = sae->MaxValues->Perception->Diamorfina;

    if (sae->MinValues->Perception->Piperydyna > (*target)->Piperydyna)
        (*target)->Piperydyna = sae->MinValues->Perception->Piperydyna;
    if (sae->MaxValues->Perception->Piperydyna < (*target)->Piperydyna)
        (*target)->Piperydyna = sae->MaxValues->Perception->Piperydyna;
}
