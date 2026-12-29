// address: 0x1404612b0
// name: ATDE_Amfetamina_Constructor
// uses: ATriggeredDrugEffect_Constructor = 0x140462260
// uses: Unknown_141192150 = 0x141192150
// uses: Unknown_141fa6ea0 = 0x141fa6ea0
//
#include "core.h"

void* ATriggeredDrugEffect_Constructor(void* obj);
void Unknown_141192150(void* obj, uint8 flag);
void Unknown_141fa6ea0(void);

void* ATDE_Amfetamina_Constructor(void* obj)
{
    ATriggeredDrugEffect_Constructor(obj);
    *(unsigned char*)((char*)obj + 0x34) &= 0xf9;
    *(void**)obj = (void*)&Unknown_141fa6ea0;
    Unknown_141192150(obj, 0);
    *(unsigned int*)((char*)obj + 0x32c) = 3;
    return obj;
}
