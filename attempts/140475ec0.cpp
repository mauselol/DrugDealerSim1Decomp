// address: 0x140475ec0
// name: ATS_Manager::GetAvailableTeleportDestinations
// attempt: 41 of 904 bytes right, 48 of 195 instructions match
// uses: ATS_Manager::ValidateActorIndex = 0x140493dd0
// uses: ATS_Manager::TranslateActorToDataIndex = 0x140493300
// uses: FStringCopyConstruct = 0x14024f5d0
// uses: TArray12ResizeForCopy = 0x14048b4f0
// uses: TArray12ResizeGrow = 0x14048b8d0
// uses: FMemoryFree = 0x1404ec100
// uses: FMemoryMove = 0x141e3e34a
#include "types/ATS_Manager.h"
#include "types/FTS_AvailableDestinations.h"
#include <intrin.h>

struct FElem12
{
    uint8 Data[0xc];
};

void FStringCopyConstruct(FString* out, const FString& source);
void TArray12ResizeForCopy(TArray<FElem12>* arr, int32 newMax, int32 prevMax);
void TArray12ResizeGrow(TArray<FElem12>* arr, int32 oldNum);
void FMemoryFree(void* ptr);
extern "C" void* FMemoryMove(void* dest, const void* source, uint64 size);

static __forceinline void AddDestination(TArray<FTS_AvailableDestinations>& list, int32 start, int32 end, float length)
{
    int32 index = list.Num++;
    if (list.Num > list.Max)
        TArray12ResizeGrow(reinterpret_cast<TArray<FElem12>*>(&list), index);
    list.Data[index].StartEntrenceIndex = start;
    list.Data[index].EndEntrenceIndex = end;
    list.Data[index].TunnelLength = length;
}

static __forceinline int32 FindConnection(const TArray<FTS_ConnectionData>& connections, int32 indexA, int32 indexB)
{
    if (connections.Num < 1)
        return -1;
    for (const FTS_ConnectionData& connection : connections)
    {
        if ((connection.EntIndexA == indexA && connection.EntIndexB == indexB) ||
            (connection.EntIndexB == indexA && connection.EntIndexA == indexB))
            return connection.ConnectionIndex;
    }
    return -1;
}

static __forceinline bool IsConnected(const TArray<FTS_ConnectionData>& connections, int32 indexA, int32 indexB)
{
    int32 index = FindConnection(connections, indexA, indexB);
    return index >= 0 && connections.Data[index].Done == true && !connections.Data[index].BeeingRaided;
}

static __forceinline float Distance(const FVector& a, const FVector& b)
{
    float x = a.X - b.X;
    float y = a.Y - b.Y;
    float z = a.Z - b.Z;
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x * x + y * y + z * z)));
}

bool ATS_Manager::GetAvailableTeleportDestinations(int32 actorIndex, TArray<FTS_AvailableDestinations>& destinations)
{
    if (!ValidateActorIndex(actorIndex))
        return false;
    int32 dataIndex = TranslateActorToDataIndex(actorIndex);
    if (dataIndex >= EntrencesData.Num)
        return false;

    FVector startLocation = EntrencesData.Data[dataIndex].EntrenaceLoc;
    FString startName;
    FStringCopyConstruct(&startName, EntrencesData.Data[dataIndex].EntrenceName);
    int32 count = 0;
    TArray<FTS_AvailableDestinations> found;
    found.Data = 0;
    found.Num = 0;
    found.Max = 0;
    for (int32 i = 0; i < EntrencesData.Num; ++i)
    {
        FVector location = EntrencesData.Data[i].EntrenaceLoc;
        FString name;
        FStringCopyConstruct(&name, EntrencesData.Data[i].EntrenceName);
        int32 otherIndex = EntrencesData.Data[i].EntranceActorIndex;
        if (i != dataIndex && IsConnected(EntConnections, actorIndex, otherIndex))
        {
            AddDestination(found, actorIndex, otherIndex, Distance(location, startLocation));
            ++count;
        }
        if (name.Text.Data)
            FMemoryFree(name.Text.Data);
    }

    bool result = false;
    if (count > 0)
    {
        if (&destinations != &found)
        {
            int32 previousMax = destinations.Max;
            destinations.Num = found.Num;
            if (found.Num || previousMax)
            {
                TArray12ResizeForCopy(reinterpret_cast<TArray<FElem12>*>(&destinations), found.Num, previousMax);
                FMemoryMove(destinations.Data, found.Data, (uint64)((int64)found.Num * 12));
            }
            else
                destinations.Max = found.Num;
        }
        result = true;
    }
    if (found.Data)
        FMemoryFree(found.Data);
    if (startName.Text.Data)
        FMemoryFree(startName.Text.Data);
    return result;
}
