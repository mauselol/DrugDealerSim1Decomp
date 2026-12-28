// address: 0x140482830
// name: ALockpickPuzzle::Unknown_140482830
// uses: ALockpickPuzzle::Unknown_1404a3080 = 0x1404a3080
// uses: ALockpickPuzzle::RandomizeShake = 0x1404853d0
// uses: ALockpickPuzzle::EndTakingDamage = 0x1404a3040
// uses: ALockpickPuzzle::Unknown_1404a3000 = 0x1404a3000
#include "types/ALockpickPuzzle.h"

void ALockpickPuzzle::Unknown_140482830(float damage, bool shake)
{
    if (damage > 0.0f && !isTakingDamage)
    {
        isTakingDamage = true;
        Unknown_1404a3080();
        if (shake == true)
            RandomizeShake();
    }
    if (isTakingDamage == true && damage == 0.0f)
    {
        isTakingDamage = false;
        EndTakingDamage();
    }
    bobbyPinHealth -= damage;
    if (bobbyPinHealth <= 0.0f)
    {
        boobyPinBroke = true;
        Unknown_1404a3000();
        bobbyPinAngle = 0.0f;
        flag43e = false;
        flag43f = false;
    }
}
