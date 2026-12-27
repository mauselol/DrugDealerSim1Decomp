// address: 0x140477e60
// name: ALockpickPuzzle::GetDifficultyMeta
#include "types/ALockpickPuzzle.h"

float ALockpickPuzzle::GetDifficultyMeta(int32 metaIndex)
{
    switch (metaIndex)
    {
    case 0:
        return dfcRangeMin.Data[difficultyLevel];
    case 1:
        return dfcRangeMax.Data[difficultyLevel];
    case 2:
        return screwDriverRangeMin.Data[difficultyLevel];
    case 3:
        return screwDriverRangeMax.Data[difficultyLevel];
    case 4:
        return difficultyAngleMargins.Data[difficultyLevel];
    case 5:
        return difficultyTimeMargins.Data[difficultyLevel];
    case 6:
        return targetedBobbyPinAngle - difficultyRotationMarginBefore.Data[difficultyLevel];
    case 7:
        return difficultyRotationMarginAfter.Data[difficultyLevel] + targetedBobbyPinAngle;
    case 8:
        return targetedScrewDriverAngle - GetDifficultyMeta(4);
    case 9:
        return GetDifficultyMeta(4) + targetedScrewDriverAngle;
    case 10:
        return difficultyUnlockingTimes.Data[difficultyLevel];
    case 11:
        return difficultyHealthDrops.Data[difficultyLevel];
    case 12:
        return targetedScrewDriverAngle - targetedScrewDriverAngle * difficultyScrewDriverFactorA.Data[difficultyLevel];
    case 13:
        return targetedScrewDriverAngle - targetedScrewDriverAngle * difficultyScrewDriverFactorB.Data[difficultyLevel];
    default:
        return 0.0f;
    }
}
