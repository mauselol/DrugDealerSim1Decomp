// address: 0x14048e5b0
// name: UDayConditionsLogger_UE::SetValueByIndex
// attempt: 513 of 541 bytes right, 131 of 140 instructions match
// uses: Lerp = 0x140495e80
#include "types/UDayConditionsLogger_UE.h"

float Lerp(float from, float to, float progress);

static inline float LerpBetween(float from, float to, float progress)
{
    return from > to ? Lerp(to, from, 1.0f - progress) : Lerp(from, to, progress);
}

void UDayConditionsLogger_UE::SetValueByIndex(int32 index, float value)
{
    curWriteIndex = index;
    if (commitingMode == true)
    {
        int32 last = lastWriteIndex;
        if (last >= 0 && last + 1 < index)
        {
            float lastValue = vals.Data[last];
            int32 span = index - last;
            for (int32 i = last + 1; i < index; ++i)
            {
                tempDebProgress = (float)(i - lastWriteIndex) / (float)span;
                vals.Data[i] = LerpBetween(lastValue, value, tempDebProgress);
            }
        }
        else if (startCommitVal >= 0.0f && index > 0 && firstCommitIndex < 0)
        {
            for (int32 i = 0; i < index; ++i)
            {
                float start = startCommitVal;
                tempDebProgress = (float)i / (float)index;
                float* data = vals.Data;
                data[i] = LerpBetween(start, value, tempDebProgress);
            }
        }
        vals.Data[index] = value;
        lastWriteIndex = index;
        if (firstCommitIndex < 0)
            firstCommitIndex = index;
        lastWriteIndex = index;
    }
    else
        vals.Data[index] = value;
}
