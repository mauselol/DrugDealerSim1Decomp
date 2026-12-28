// address: 0x1404793a0
// name: ATS_Manager::GetRaidDeepSeek
#include "types/ATS_Manager.h"

int32 ATS_Manager::GetRaidDeepSeek(int32 index)
{
    int32 count = DEARaidSeekDeep.Num;
    if (count >= 1)
    {
        if (index >= count)
            index = count - 1;
        return DEARaidSeekDeep.Data[index];
    }
    return DEARaidSeekBaseDeep;
}
