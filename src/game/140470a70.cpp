// address: 0x140470a70
// name: Unknown_140470a70
#include "core.h"

void Unknown_140470a70(void* self)
{
    uint8* p = (uint8*)self;
    int64 row = *(int32*)p;
    int64 col = *(int32*)(p + 4);
    int64 index = row * 9 + col;
    uint8* owner = *(uint8**)(p + 8);
    uint8* table = *(uint8**)(owner + 8);
    uint8* item = *(uint8**)(table + index * 8 + 0x78);
    *(void**)(p + 0x10) = item;
    *(void**)(p + 0x18) = *(void**)(item + 0x40);
    *(void**)(p + 0x20) = *(void**)(item + 0x30);
    *(void**)(p + 0x28) = *(void**)(item + 0x38);
    *(void**)(p + 0x30) = *(void**)(item + 0x48);
    *(void**)(p + 0x38) = *(void**)(item + 0x50);
}
