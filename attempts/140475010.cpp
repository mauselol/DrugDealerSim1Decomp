// address: 0x140475010
// name: ATS_Manager::FindConnectionIndex
// attempt: 5 of 85 bytes right, 4 of 24 instructions match
#include "types/ATS_Manager.h"

int32 ATS_Manager::FindConnectionIndex(int32 indexA, int32 indexB)
{
    if (EntConnections.Num < 1)
        return -1;
    for (int32 i = 0; i < EntConnections.Num; ++i)
    {
        const FTS_ConnectionData& conn = EntConnections.Data[i];
        if ((conn.EntIndexA == indexA && conn.EntIndexB == indexB) ||
            (conn.EntIndexB == indexA && conn.EntIndexA == indexB))
            return conn.ConnectionIndex;
    }
    return -1;
}
