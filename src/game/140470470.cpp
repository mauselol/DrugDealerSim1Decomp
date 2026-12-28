// address: 0x140470470
// name: Unknown_140470470
// Clamps a spirit effect between the limits in ASubstancesAndEffects.
#include "types/ASubstancesAndEffects.h"
#include "types/USDB_BodyHealthComp.h"
#include "types/UEB_Spirit.h"

void Unknown_140470470(UEB_Spirit** spirit, ASubstancesAndEffects* sae)
{
    if (sae->MinValues->Spirit->Afraid > (*spirit)->Afraid)
        (*spirit)->Afraid = sae->MinValues->Spirit->Afraid;
    if (sae->MaxValues->Spirit->Afraid < (*spirit)->Afraid)
        (*spirit)->Afraid = sae->MaxValues->Spirit->Afraid;
    if (sae->MinValues->Spirit->Agrresive > (*spirit)->Agrresive)
        (*spirit)->Agrresive = sae->MinValues->Spirit->Agrresive;
    if (sae->MaxValues->Spirit->Agrresive < (*spirit)->Agrresive)
        (*spirit)->Agrresive = sae->MaxValues->Spirit->Agrresive;
    if (sae->MinValues->Spirit->Sad > (*spirit)->Sad)
        (*spirit)->Sad = sae->MinValues->Spirit->Sad;
    if (sae->MaxValues->Spirit->Sad < (*spirit)->Sad)
        (*spirit)->Sad = sae->MaxValues->Spirit->Sad;
    if (sae->MinValues->Spirit->Happy > (*spirit)->Happy)
        (*spirit)->Happy = sae->MinValues->Spirit->Happy;
    if (sae->MaxValues->Spirit->Happy < (*spirit)->Happy)
        (*spirit)->Happy = sae->MaxValues->Spirit->Happy;
    if (sae->MinValues->Spirit->Calm > (*spirit)->Calm)
        (*spirit)->Calm = sae->MinValues->Spirit->Calm;
    if (sae->MaxValues->Spirit->Calm < (*spirit)->Calm)
        (*spirit)->Calm = sae->MaxValues->Spirit->Calm;
    if (sae->MinValues->Spirit->Enraged > (*spirit)->Enraged)
        (*spirit)->Enraged = sae->MinValues->Spirit->Enraged;
    if (sae->MaxValues->Spirit->Enraged < (*spirit)->Enraged)
        (*spirit)->Enraged = sae->MaxValues->Spirit->Enraged;
}
