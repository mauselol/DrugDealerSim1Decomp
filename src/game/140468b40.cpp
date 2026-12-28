// address: 0x140468b40
// name: ATS_Manager::AddMoneyToConnection
// uses: Unknown_1402ff420 = 0x1402ff420
// uses: ATS_Manager::GetCurrentGameTime = 0x1404772a0
#include "types/ATS_Manager.h"

void Unknown_1402ff420(void* arr, int32 prevNum);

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
            Unknown_1402ff420(&log, index);
        FTS_PayData& payment = log.Data[index];
        payment.PayTime = time;
        payment.PayedAmount = amount;
        LastDugDistance = connection.DugDistance;
        LastMoneyTake = time;
        LastMoneyAmount = connection.MoneyForDig;
        // NOTE: reading the result through a reference makes the compiler place the
        // return copy after the Last* stores, as the game does.
        const int32& result = index;
        return result;
    }
    return -1;
}
