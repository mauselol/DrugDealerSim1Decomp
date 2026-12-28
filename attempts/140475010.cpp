// address: 0x140475010
// name: ATS_Manager::FindConnectionIndex
// attempt: 9 of 85 bytes right, 5 of 24 instructions match
#include "types/ATS_Manager.h"

int32 ATS_Manager::FindConnectionIndex(int32 indexA, int32 indexB)
{
    if (EntConnections.Num < 1)
        return -1;
    const FTS_ConnectionData* conn = EntConnections.Data;
    const FTS_ConnectionData* end = conn + EntConnections.Num;
    for (; conn != end; ++conn)
    {
        if ((conn->EntIndexA == indexA && conn->EntIndexB == indexB) ||
            (conn->EntIndexB == indexA && conn->EntIndexA == indexB))
            return conn->ConnectionIndex;
    }
    return -1;
}
