// address: 0x1404782e0
// name: ATS_Manager_GetEntrencesData
// uses: sub_140466f80 = 0x140466f80
#include "types/ATS_Manager.h"
#include "types/FStringIntMap.h"

FStringIntMap* sub_140466f80(FStringIntMap* to, const FStringIntMap* from);

FStringIntMap* ATS_Manager_GetEntrencesData(ATS_Manager* aThis, FStringIntMap* out)
{
    // Keep the original ordered stores: otherwise MSVC moves FirstFreeIndex ahead of the array initialization.
    volatile FStringIntMap* vout = out;
    out->Sparse.Elements.Data = nullptr;
    out->Sparse.Elements.Num = 0;
    out->Sparse.Elements.Max = 0;
    out->Sparse.Flags.SecondaryData = nullptr;
    out->Sparse.Flags.NumBits = 0;
    out->Sparse.Flags.MaxBits = 0;
    vout->Sparse.FirstFreeIndex = -1;
    vout->Sparse.NumFreeIndices = 0;
    vout->Hash.Secondary = nullptr;
    vout->HashSize = 0;
    sub_140466f80(out, reinterpret_cast<const FStringIntMap*>(aThis->EntrancesIndex_raw));
    return out;
}
