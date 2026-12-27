// address: 0x140495ef0
// name: UShiroBlueprint::extrapolateTest
// uses: EvalTimeCurve = 0x140498f30
#include "types/UShiroBlueprint.h"

float EvalTimeCurve(float input, float minX, float maxX, const float* times, const float* values, int32 count);

float UShiroBlueprint::extrapolateTest(float unusedA, float unusedB, float value)
{
    float times[] = { 5.0f, 10.0f, 15.0f, 20.0f };
    float values[] = { 0.0f, 40.0f, 70.0f, 30.0f };
    return EvalTimeCurve(value, 0.0f, 0.0f, times, values, 4);
}