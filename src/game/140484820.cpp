// address: 0x140484820
// name: ATS_Manager::PrintEntData
// uses: StringIntMapFindId = 0x14029ed40
#include "types/ATS_Manager.h"

struct FSetElementId
{
    int32 Index;
};

FSetElementId* StringIntMapFindId(const void* map, FSetElementId* outId, const FString* key);

void ATS_Manager::PrintEntData()
{
    if (EntrencesData.Num >= 1)
    {
        for (FTS_EntrenceData& entrance : EntrencesData)
        {
            FSetElementId id;
            if (StringIntMapFindId(EntrancesIndex_raw, &id, &entrance.EntrenceName)->Index != -1)
            {
                // NOTE: the game repeats the lookup and ignores its result.
                FSetElementId otherId;
                StringIntMapFindId(EntrancesIndex_raw, &otherId, &entrance.EntrenceName);
            }
        }
    }
}
