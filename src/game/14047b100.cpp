// address: 0x14047b100
// name: ATS_Manager::GlobalRaidStart
// uses: ATS_Manager::StartDEARaid = 0x14048f5e0
#include "types/ATS_Manager.h"

void ATS_Manager::GlobalRaidStart(int32 entranceIndex, int32 raidLevel, float raidTime)
{
    int32 seekDeep;
    if (DEARaidSeekDeep.Num >= 1)
    {
        int32 index = raidLevel;
        if (index >= DEARaidSeekDeep.Num)
            index = DEARaidSeekDeep.Num - 1;
        seekDeep = DEARaidSeekDeep.Data[index];
    }
    else
        seekDeep = DEARaidSeekBaseDeep;
    raidDifficultyLevel = raidLevel;
    if (!HasCooldownLock)
    {
        LastRaidConnectionLoss = 0;
        LastRaidEntrancesLoss = 0;
        LastRaidUpgradeLoss = 0;
    }
    StartDEARaid(entranceIndex, seekDeep, raidTime);
}
