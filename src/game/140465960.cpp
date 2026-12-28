// address: 0x140465960
// name: FreeConnectionList
// uses: FMemoryFree = 0x1404ec100
#include "core.h"

// 0xa8-byte elements with two heap pointers each.
struct ConnectionEntry
{
    uint8 unknown_00[0x40];
    void* first;        // 0x40
    uint8 unknown_48[0x8];
    void* second;       // 0x50
    uint8 unknown_58[0x50];
};

void FMemoryFree(void* ptr);

void FreeConnectionList(TArray<ConnectionEntry>* list)
{
    ConnectionEntry* entry = list->Data;
    for (int32 i = list->Num; i != 0; --i, ++entry)
    {
        if (entry->second)
            FMemoryFree(entry->second);
        if (entry->first)
            FMemoryFree(entry->first);
    }
    if (list->Data)
        FMemoryFree(list->Data);
}
