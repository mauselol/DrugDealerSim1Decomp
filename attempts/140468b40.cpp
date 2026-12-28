// address: 0x140468b40
// name: ATS_Manager::AddMoneyToConnection
// attempt: 171 of 230 bytes right, 53 of 57 instructions match
// uses: TArrayPayDataResizeGrow = 0x1402ff420
// uses: ATS_Manager::GetCurrentGameTime = 0x1404772a0
#include "types/ATS_Manager.h"

void TArrayPayDataResizeGrow(TArray<FTS_PayData>* arr, int32 prevNum);

int32 ATS_Manager::AddMoneyToConnection(int32 connectionIndex, float amount)
{
    if (connectionIndex < EntConnections.Num)
    {
        FTS_ConnectionData& connection = EntConnections.Data[connectionIndex];
        if (connection.Done)
            return -2;

        float time = GetCurrentGameTime();
        connection.MoneyForDig += amount;
        auto& log = connection.PayLog;
        int32 index = log.Num++;
        if (log.Num > log.Max)
            TArrayPayDataResizeGrow(&log, index);
        FTS_PayData& payment = log.Data[index];
        payment.PayTime = time;
        payment.PayedAmount = amount;
        LastDugDistance = connection.DugDistance;
        LastMoneyTake = time;
        LastMoneyAmount = connection.MoneyForDig;
        return log.Num - 1;
    }
    return -1;
}
