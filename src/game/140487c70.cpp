// address: 0x140487c70
// name: ATS_Manager::RecalcProgressReportsForConn
#include "types/ATS_Manager.h"

void ATS_Manager::RecalcProgressReportsForConn(int32 connectionIndex)
{
    if (connectionIndex < EntConnections.Num)
    {
        const TArray<float>& dug = dugReportSteps;
        const TArray<float>& raid = raidReportSteps;
        int32 dugCount = dugReportSteps.Num;
        int32 raidCount = raidReportSteps.Num;
        for (int32 i = 0; i < dugCount; ++i)
        {
            if (!(EntConnections.Data[connectionIndex].LastReportedProgress >= dug.Data[i]))
            {
                EntConnections.Data[connectionIndex].NextProgressReport = dug.Data[i];
                break;
            }
        }
        for (int32 i = 0; i < raidCount; ++i)
        {
            if (!(EntConnections.Data[connectionIndex].LastReportedRaidProgress >= raid.Data[i]))
            {
                EntConnections.Data[connectionIndex].NextRaidProgressReport = raid.Data[i];
                break;
            }
        }
    }
}
