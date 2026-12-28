// address: 0x140478790
// name: Unknown_140478790
// The class cannot be told: the only caller is generated code, and many classes have 8 bytes at 0x330.
#include "core.h"

uint64 Unknown_140478790(void* obj)
{
    return *(uint64*)((uint8*)obj + 0x330);
}
