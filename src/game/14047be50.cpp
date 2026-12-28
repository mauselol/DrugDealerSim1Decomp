// address: 0x14047be50
// name: USDB_BodyHealthComp::InitBucketAsMinClamp
// uses: UEB_Perception::InitAsMaxClamp = 0x14047b6a0
#include "types/USDB_BodyHealthComp.h"
#include "types/UEB_BodyHealth.h"
#include "types/UEB_Spirit.h"
#include "types/UEB_Perception.h"
#include "types/UEB_BrainFunctions.h"
#include "types/UEB_Physical.h"

void USDB_BodyHealthComp::InitBucketAsMinClamp()
{
    UEB_BodyHealth* health = MainBodyHealth;
    health->nervousSystem = 1.0f;
    health->digestiveSystem = 1.0f;
    health->urinaryTract = 1.0f;
    health->liver = 1.0f;
    health->kidneys = 1.0f;
    health->circulatory = 1.0f;
    health->respiratory = 1.0f;
    health->heart = 1.0f;

    UEB_Spirit* spirit = Spirit;
    spirit->Afraid = 1.2f;
    spirit->Agrresive = 1.4f;
    spirit->Sad = 1.5f;
    spirit->Happy = 1.5f;
    spirit->Calm = 1.2f;
    spirit->Enraged = 1.0f;

    Perception->InitAsMaxClamp();

    UEB_BrainFunctions* brain = brainFuncs;
    brain->Mathematics = 1.0f;
    brain->Navigation = 1.0f;
    brain->Observation = 1.0f;
    brain->Communication = 1.0f;

    UEB_Physical* physical = Physical;
    physical->MovementSpeed = 1.3f;
    physical->staminaMultiplier = 1.7f;
    physical->MovementCoordination = 1.5f;
    physical->IrisDisfunction = 1.0f;
    physical->Seizures = 2.0f;
}
