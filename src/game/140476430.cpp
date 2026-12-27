// address: 0x140476430
// name: ATS_Manager::GetConnectionMeterRate
// uses: CopyConnectionData = 0x140463690
// uses: FMemoryFree = 0x1404ec100
#include "types/ATS_Manager.h"

FTS_ConnectionData* CopyConnectionData(FTS_ConnectionData* dst, const FTS_ConnectionData* src);
void FMemoryFree(void* ptr);

float ATS_Manager::GetConnectionMeterRate(int32 connectionIndex)
{
    if (connectionIndex < EntConnections.Num)
    {
        FTS_ConnectionData conn;
        CopyConnectionData(&conn, &EntConnections.Data[connectionIndex]);
        float rate = conn.CurrentHourCost / conn.CurrentDigSpeedPerHour + conn.CurrentMeterCost;
        if (conn.UpgradesLog.Data)
        {
            FMemoryFree(conn.UpgradesLog.Data);
        }
        if (conn.PayLog.Data)
        {
            FMemoryFree(conn.PayLog.Data);
        }
        return rate;
    }
    return 0.0f;
}
