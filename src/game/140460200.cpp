// address: 0x140460200
// name: ASeasonAstralProfile_Constructor
// uses: Unknown_141174200 = 0x141174200
// uses: VTable_141fa1968 = 0x141fa1968
#include "core.h"

struct Unknown_140460200_This {
    void* vfptr;        // 0x0
    uint8 unknown_08[0x34 - 8];
    uint8 flags_0x34;   // 0x34
    uint8 unknown_35[0x330 - 0x35];
    float f_0x330;      // 0x330 = 66.5f
    float f_0x334;      // 0x334 = 1.0f
    float f_0x338;      // 0x338 = 12.0f
    float f_0x33c;      // 0x33c = 15.0f
};

extern void* VTable_141fa1968[];
extern void* Unknown_141174200(void*);

Unknown_140460200_This* ASeasonAstralProfile_Constructor(Unknown_140460200_This* aThis)
{
    Unknown_141174200(aThis);
    aThis->flags_0x34 |= 2;
    aThis->vfptr = VTable_141fa1968;
    aThis->f_0x330 = 66.5f;
    aThis->f_0x334 = 1.0f;
    aThis->f_0x338 = 12.0f;
    aThis->f_0x33c = 15.0f;
    return aThis;
}
