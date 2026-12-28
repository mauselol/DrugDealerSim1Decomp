// address: 0x1404771c0
// name: AWorldTimeAndConditions::GetCurrentFloatHour
// attempt: 13 of 103 bytes right, 5 of 26 instructions match
#include <intrin.h>
#include "types/ATimeProfile.h"
#include "types/AWorldTimeAndConditions.h"

float AWorldTimeAndConditions::GetCurrentFloatHour()
{
    const __m128 c = _mm_set_ss(1.0f / 60.0f);
    if (timeProfileInstance) {
        int32 s = (int32)timeProfileInstance->iSec;
        float b = (float)timeProfileInstance->iMinute;
        float result = (float)s;
        result = _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(result), c));
        result = result + b;
        result = _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(result), c));
        result = result + (float)timeProfileInstance->iHour;
        return result;
    }
    return _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss((float)0), c)) + (float)(int32)0;
}
