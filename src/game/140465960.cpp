// address: 0x140465960
// name: FreeConnectionList
// uses: FMemoryFree = 0x1404ec100
#include "types/FTS_ConnectionData.h"

void FMemoryFree(void* ptr);

void FreeConnectionList(TArray<FTS_ConnectionData>* list)
{
    FTS_ConnectionData* entry = list->Data;
    for (int32 i = list->Num; i != 0; --i, ++entry)
    {
        if (entry->UpgradesLog.Data)
            FMemoryFree(entry->UpgradesLog.Data);
        if (entry->PayLog.Data)
            FMemoryFree(entry->PayLog.Data);
    }
    if (list->Data)
        FMemoryFree(list->Data);
}
