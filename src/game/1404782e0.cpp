// address: 0x1404782e0
// name: Unknown_1404782e0
// uses: sub_140466f80 = 0x140466f80
#include "types/ATS_Manager.h"

// The TMap<FString, int32> copied from the ATS_Manager entrance index map. Only the fields
// this function writes are known; the rest are filled by sub_140466f80.
struct FStringIntMap {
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

FStringIntMap* sub_140466f80(FStringIntMap* to, const FStringIntMap* from);

FStringIntMap* Unknown_1404782e0(ATS_Manager* aThis, FStringIntMap* out)
{
    volatile FStringIntMap* vout = out;
    vout->f00 = nullptr;
    vout->f08 = nullptr;
    vout->f20 = nullptr;
    vout->f28 = nullptr;
    vout->i30 = -1;
    vout->i34 = 0;
    vout->f40 = nullptr;
    vout->i48 = 0;
    sub_140466f80(out, reinterpret_cast<const FStringIntMap*>(aThis->EntrancesIndex_raw));
    return out;
}
