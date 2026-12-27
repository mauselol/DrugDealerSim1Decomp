// address: 0x1404793d0
// name: ATS_Manager::GetRaidSpeedSeek
#include "types/ATS_Manager.h"

float ATS_Manager::GetRaidSpeedSeek(int32 depth)
{
    if (DEARaidSeekSpeed.Num >= 1)
    {
        if (depth >= DEARaidSeekSpeed.Num)
            depth = DEARaidSeekSpeed.Num - 1;
        return DEARaidSeekSpeed.Data[depth];
    }
    return DEARaidSeekSpeedMetersPerGameHour;
}
