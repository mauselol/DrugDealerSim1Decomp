// address: 0x1404955d0
// name: ATrainControllerCode::calcSegmentDistanceToLeader
#include "types/ATrainControllerCode.h"
#include "types/ATrainRealSegment.h"

float ATrainControllerCode::calcSegmentDistanceToLeader(int32 segmentIndex)
{
    float totalDistance = 0.0f;
    if (segmentsInit > 0)
    {
        for (int32 i = 0; i <= segmentIndex; ++i)
        {
            totalDistance += segments[i]->modelLength;
        }
    }
    return totalDistance;
}
