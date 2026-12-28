// address: 0x140495680
// name: ATrainControllerCode::calcSingleSegment
#include "types/ATrainControllerCode.h"
#include "types/ATrainRealSegment.h"

void ATrainControllerCode::calcSingleSegment(ATrainRealSegment* segment)
{
    if (segment == nullptr)
        return;
    if (segment->hasEngine == true)
    {
        if (segment->backwardDirectionEngine == false)
        {
            forwardEnginePower += segment->enginePower;
        }
        else
        {
            backwardEnginePower += segment->enginePower;
        }
    }
    totalWeigth += segment->weigth;
}
