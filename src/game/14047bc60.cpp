// address: 0x14047bc60
// name: USDB_BodyHealthComp_InitBucketAsFactors
#include "types/USDB_BodyHealthComp.h"
#include "types/UEB_BodyHealth.h"
#include "types/UEB_Spirit.h"
#include "types/UEB_Perception.h"
#include "types/UEB_BrainFunctions.h"
#include "types/UEB_Physical.h"

// Class evidence: ASubstancesAndEffects::ClassInit passes its FactorDefaults.
void USDB_BodyHealthComp_InitBucketAsFactors(USDB_BodyHealthComp* self)
{
    UEB_BodyHealth* health = self->MainBodyHealth;
    health->nervousSystem = 0.0f;
    health->digestiveSystem = 0.0f;
    health->urinaryTract = 0.0f;
    health->liver = 0.0f;
    health->kidneys = 0.0f;
    health->circulatory = 0.0f;
    health->respiratory = 0.0f;
    health->heart = 0.0f;

    UEB_Spirit* spirit = self->Spirit;
    spirit->Afraid = 0.0f;
    spirit->Agrresive = 0.0f;
    spirit->Sad = 0.0f;
    spirit->Happy = 0.0f;
    spirit->Calm = 0.0f;
    spirit->Enraged = 0.0f;

    UEB_Perception* perception = self->Perception;
    perception->soundHal = 0.0f;
    perception->VoiceHal = 0.0f;
    perception->Scotomas = 0.0f;
    perception->ColorTrans = 0.0f;
    perception->SizeTrans = 0.0f;
    perception->Contours = 0.0f;
    perception->ImgCreation = 0.0f;
    perception->SelfHearthHear = 0.0f;
    perception->TimeMultiplier = 1.0f;
    perception->FOVMultiplier = 1.0f;
    perception->THC = 0.0f;
    perception->THCSativa = 0.0f;
    perception->Amfetamina = 0.0f;
    perception->Metaamfetamina = 0.0f;
    perception->MDMA = 0.0f;
    perception->Ergolina = 0.0f;
    perception->Tryptamina = 0.0f;
    perception->Psylocybina = 0.0f;
    perception->Alkaloid = 0.0f;
    perception->Diamorfina = 0.0f;
    perception->Piperydyna = 0.0f;

    UEB_BrainFunctions* brain = self->brainFuncs;
    brain->Mathematics = 0.0f;
    brain->Navigation = 0.0f;
    brain->Observation = 0.0f;
    brain->Communication = 0.0f;

    UEB_Physical* physical = self->Physical;
    physical->MovementSpeed = 1.0f;
    physical->staminaMultiplier = 1.0f;
    physical->MovementCoordination = 0.0f;
    physical->IrisDisfunction = 0.0f;
    physical->Seizures = 0.0f;
}
