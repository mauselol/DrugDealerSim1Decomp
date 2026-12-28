// address: 0x140474ae0
// name: UDayConditionsLogger_UE::EndCommitSession
// uses: Lerp = 0x140495e80
#include "types/UDayConditionsLogger_UE.h"

float Lerp(float from, float to, float amount);

static inline float LerpClamped(float from, float to, float amount)
{
    if (amount <= 0.0f) return from;
    if (amount >= 1.0f) return to;
    if (from == to) return from;
    if (from > to) return Lerp(to, from, 1.0f - amount);
    return from + (to - from) * amount;
}

void UDayConditionsLogger_UE::EndCommitSession(float endValue, bool fillRemaining)
{
    commitingMode = false;
    if (fillRemaining == true)
    {
        if (lastWriteIndex < -1) lastWriteIndex = -1;
        int32 count = markupsPerHour * hoursCount;
        float start = 0.0f;

        if (lastWriteIndex >= 0)
            start = vals.Data[lastWriteIndex];
        else if (startCommitVal >= 0.0f)
            start = startCommitVal;

        float remaining = float(count - lastWriteIndex);
        for (int32 i = lastWriteIndex + 1; i < count; ++i)
        {
            auto step = i - lastWriteIndex;

            tempDebProgress = (step / remaining);
            calcProgresses.Data[i] = (step / remaining);
            auto progress = step / remaining;
            vals.Data[i] = LerpClamped(start, endValue, progress);
        }
    }
    lastWriteIndex = -1;
    firstCommitIndex = -1;
}
