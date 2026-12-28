// address: 0x1404793a0
// name: ATS_Manager::GetRaidDeepSeek
// attempt: 32 of 32 bytes right, 9 of 10 instructions match
// uses: Unknown_1404793c0 = 0x1404793c0
#include "types/ATS_Manager.h"

int32 Unknown_1404793c0(void* obj);

int32 ATS_Manager::GetRaidDeepSeek(int32 index)
{
    int32 count = DEARaidSeekDeep.Num;
    if (count >= 1)
    {
        if (index >= count)
            index = count - 1;
        return DEARaidSeekDeep.Data[index];
    }
    return Unknown_1404793c0(this);
}
