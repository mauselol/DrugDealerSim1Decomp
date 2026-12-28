// address: 0x140475010
// name: ATS_Manager::FindConnectionIndex
#include "types/ATS_Manager.h"

int32 ATS_Manager::FindConnectionIndex(int32 indexA, int32 indexB)
{
    if (EntConnections.Num < 1)
        return -1;
    TArray<FTS_ConnectionData>& arr = EntConnections;
    const FTS_ConnectionData* conn = arr.Data;
    const FTS_ConnectionData* end = conn + arr.Num;
    for (; conn != end; ++conn)
    {
        if ((conn->EntIndexA == indexA && conn->EntIndexB == indexB) ||
            (conn->EntIndexB == indexA && conn->EntIndexA == indexB))
            return conn->ConnectionIndex;
    }
    return -1;
}
