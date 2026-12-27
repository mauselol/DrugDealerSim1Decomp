// address: 0x140474e80
// name: UShiroBlueprint::FastProportions
// uses: InverseLerp = 0x140499230
// uses: Lerp = 0x140495e80
#include "types/UShiroBlueprint.h"

float InverseLerp(float from, float to, float value, bool unbound);
float Lerp(float from, float to, float amount);

float UShiroBlueprint::FastProportions(float minTargetRange, float maxTargetRange, float workValue, bool unboundBounds,
                                       float minBaseRange, float maxBaseRange)
{
    return Lerp(minTargetRange, maxTargetRange, InverseLerp(minBaseRange, maxBaseRange, workValue, unboundBounds));
}
