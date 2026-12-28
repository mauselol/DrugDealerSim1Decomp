// address: 0x1404782e0
// name: Unknown_1404782e0
// uses: sub_140466f80 = 0x140466f80
#include "types/ATS_Manager.h"

// Output struct filled from the ATS_Manager entrance index map. Only the fields
// this function writes are known; the rest are filled by sub_140466f80.
struct Out {
    void* f00;                                  // 0x00
    void* f08;                                  // 0x08
    uint8 gap_10[0x10];                         // 0x10
    void* f20;                                  // 0x20
    void* f28;                                  // 0x28
    int32 i30;                                  // 0x30
    int32 i34;                                  // 0x34
    uint8 gap_38[0x8];                          // 0x38
    void* f40;                                  // 0x40
    int32 i48;                                  // 0x48
};

extern void sub_140466f80(Out*, uint8*);

Out* Unknown_1404782e0(ATS_Manager* aThis, Out* out)
{
    volatile Out* vout = out;
    vout->f00 = nullptr;
    vout->f08 = nullptr;
    vout->f20 = nullptr;
    vout->f28 = nullptr;
    vout->i30 = -1;
    vout->i34 = 0;
    vout->f40 = nullptr;
    vout->i48 = 0;
    sub_140466f80(out, aThis->EntrancesIndex_raw);
    return out;
}
