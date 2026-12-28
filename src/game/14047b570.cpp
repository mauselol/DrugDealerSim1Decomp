// address: 0x14047b570
// name: Unknown_14047b570
#include "core.h"
struct Unknown_14047b570_This {
    uint8 unknown_000[0x100];
    uint64 q100;
    uint64 q108;
    uint64 q110;
    uint64 q118;
    float f120;
    float f124;
    float f128;
    uint8 unknown_12c[0x28];
};

void Unknown_14047b570(Unknown_14047b570_This* aThis)
{
    aThis->f120 = 1.0f;
    aThis->q100 = 0;
    aThis->q108 = 0;
    aThis->q110 = 0;
    aThis->q118 = 0;
    *(uint64*)((uint8*)aThis + 0x12c) = 0;
    *(uint64*)((uint8*)aThis + 0x134) = 0;
    *(uint64*)((uint8*)aThis + 0x13c) = 0;
    *(uint64*)((uint8*)aThis + 0x144) = 0;
    *(uint64*)((uint8*)aThis + 0x14c) = 0;
    aThis->f124 = 1.0f;
    aThis->f128 = 0.0f;
}
