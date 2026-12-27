// address: 0x140473e40
// name: CopyPerceptionFields
#include "types/UEB_Perception.h"

void CopyPerceptionFields(UEB_Perception** dest, UEB_Perception* source)
{
    (*dest)->innerType = source->innerType;
    (*dest)->soundHal = source->soundHal;
    (*dest)->VoiceHal = source->VoiceHal;
    (*dest)->Scotomas = source->Scotomas;
    (*dest)->ColorTrans = source->ColorTrans;
    (*dest)->SizeTrans = source->SizeTrans;
    (*dest)->Contours = source->Contours;
    (*dest)->ImgCreation = source->ImgCreation;
    (*dest)->SelfHearthHear = source->SelfHearthHear;
    (*dest)->TimeMultiplier = source->TimeMultiplier;
    (*dest)->FOVMultiplier = source->FOVMultiplier;
    (*dest)->THC = source->THC;
    (*dest)->THCSativa = source->THCSativa;
    (*dest)->Amfetamina = source->Amfetamina;
    (*dest)->Metaamfetamina = source->Metaamfetamina;
    (*dest)->MDMA = source->MDMA;
    (*dest)->Ergolina = source->Ergolina;
    (*dest)->Tryptamina = source->Tryptamina;
    (*dest)->Psylocybina = source->Psylocybina;
    (*dest)->Alkaloid = source->Alkaloid;
    (*dest)->Diamorfina = source->Diamorfina;
    (*dest)->Piperydyna = source->Piperydyna;
}
