// address: 0x140461270
// name: Unknown_140461270
// uses: Unknown_140462260 = 0x140462260
// uses: Unknown_141192150 = 0x141192150
// uses: Unknown_141fa6ea0 = 0x141fa6ea0
//
// No name is known for this one: functions.csv has none, the vtable it stores (0x141fa6ea0) is
// not claimed by any type header or solved file, and its only caller is an unnamed 13-byte
// wrapper, so it stays Unknown_<address>. Shape: it looks like a constructor - run the shared
// init at 0x140462260, clear flags at offset 0x34, store the vtable, call 0x141192150, write an
// id (9 here) at offset 0x32c and return this.
#include "core.h"

void* Unknown_140462260(void* obj);
void Unknown_141192150(void* obj, uint8 flag);
void Unknown_141fa6ea0(void);

void* Unknown_140461270(void* obj)
{
    Unknown_140462260(obj);
    *(unsigned char*)((char*)obj + 0x34) &= 0xf9;
    *(void**)obj = (void*)&Unknown_141fa6ea0;
    Unknown_141192150(obj, 0);
    *(unsigned int*)((char*)obj + 0x32c) = 9;
    return obj;
}
