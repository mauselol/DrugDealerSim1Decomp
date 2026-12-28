// address: 0x1404613f0
// name: Unknown_1404613f0
// uses: Unknown_140462260 = 0x140462260
// uses: Unknown_141192150 = 0x141192150
// uses: Unknown_141fa6ea0 = 0x141fa6ea0
//
// Same shape as 0x140461270 (constructor-like: shared init at 0x140462260, clear flags at
// offset 0x34, store vtable 0x141fa6ea0, call 0x141192150, write an id at offset 0x32c, return
// this). No name is known for it: functions.csv has none and nothing in the repo identifies the
// vtable's class, so it stays Unknown_<address>. Only the id written differs: 11 here.
#include "core.h"

void* Unknown_140462260(void* obj);
void Unknown_141192150(void* obj, uint8 flag);
void Unknown_141fa6ea0(void);

void* Unknown_1404613f0(void* obj)
{
    Unknown_140462260(obj);
    *(unsigned char*)((char*)obj + 0x34) &= 0xf9;
    *(void**)obj = (void*)&Unknown_141fa6ea0;
    Unknown_141192150(obj, 0);
    *(unsigned int*)((char*)obj + 0x32c) = 11;
    return obj;
}
