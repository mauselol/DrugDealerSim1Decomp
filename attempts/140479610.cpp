// address: 0x140479610
// name: ASubstancesAndEffects::GetSubstanceByIndex
// attempt: 135 of 187 bytes right, 33 of 56 instructions match
#include "types/ASubstancesAndEffects.h"

AActiveSubstance* ASubstancesAndEffects::GetSubstanceByIndex(int32 index)
{
    switch (index)
    {
    case 1:
        return BD_THC;
    case 2:
        return BD_THCSativa;
    case 3:
        return BD_Amfetamina;
    case 4:
        return BD_Metaamfetamina;
    case 5:
        return BD_MDMA;
    case 6:
        return BD_Ergolina;
    case 7:
        return BD_Tryptamina;
    case 8:
        return BD_Psylocybina;
    case 9:
        return BD_Alkaloid;
    case 10:
        return BD_Diamorfina;
    case 11:
        return BD_Piperydyna;
    default:
        return nullptr;
    }
}
