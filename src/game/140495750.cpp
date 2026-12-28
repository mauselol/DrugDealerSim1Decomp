// address: 0x140495750
// name: ATrainControllerCode::calcTotalWeigthAndPower
#include "types/ATrainControllerCode.h"
#include "types/ATrainRealSegment.h"

// The game inlines calcSingleSegment at both places below; this helper writes that body once.
static inline void AddSegmentPowerAndWeight(ATrainControllerCode* controller, ATrainRealSegment* segment)
{
    if (segment == nullptr)
        return;
    if (segment->hasEngine == true)
    {
        if (segment->backwardDirectionEngine == false)
            controller->forwardEnginePower += segment->enginePower;
        else
            controller->backwardEnginePower += segment->enginePower;
    }
    controller->totalWeigth += segment->weigth;
}

void ATrainControllerCode::calcTotalWeigthAndPower()
{
    forwardEnginePower = 0.0f;
    backwardEnginePower = 0.0f;
    hasForwardPower = false;
    hasBackwardPower = false;
    totalWeigth = 0.0f;

    AddSegmentPowerAndWeight(this, unknown_328);

    if (segmentsInit > 0)
    {
        for (int32 i = 0; i < segmentsInit; ++i)
            AddSegmentPowerAndWeight(this, segments[i]);
    }

    if (forwardEnginePower > 1.0f)
        hasForwardPower = true;
    if (backwardEnginePower > 1.0f)
        hasBackwardPower = true;
}
