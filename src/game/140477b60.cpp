// address: 0x140477b60
// name: UAddictionComp::GetDataLevel
#include "types/UAddictionComp.h"

float UAddictionComp::GetDataLevel(int32 index, float level)
{
    float total = 0.0f;
    if (AddictionData.Num > 0)
    {
        for (const FAddictionMark& mark : AddictionData)
        {
            if (mark.substanceIndex == index)
            {
                float contribution;
                if (level >= mark.startTime && level < mark.endTime)
                {
                    float sustainEnd = mark.startTime + mark.sustainTime;
                    if (level > sustainEnd)
                        contribution = mark.value - (mark.endTime - sustainEnd) / (level - sustainEnd) * mark.value;
                    else
                        contribution = mark.value;
                }
                else
                {
                    contribution = 0.0f;
                }
                total += contribution;
            }
        }
    }
    return total;
}
