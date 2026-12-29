// address: 0x140471650
// name: ATS_Manager::CreateNewConnection
// Returns the connection between two entrances, adding one if there is none yet.
// uses: ATS_Manager::ValidateActorIndex = 0x140493dd0
// uses: ATS_Manager::TranslateActorToDataIndex = 0x140493300
// uses: ATS_Manager::GetCurrentGameTime = 0x1404772a0
// uses: ATS_Manager::RecalcTunnelsRates = 0x140487d50
// uses: FStringCopyConstruct = 0x14024f5d0
// uses: TArray168ResizeGrow = 0x14048b960
// uses: CopyConnectionData = 0x140463690
// uses: FMemoryFree = 0x1404ec100
#include "types/ATS_Manager.h"

extern "C" float sqrtf(float x);

void FStringCopyConstruct(FString* dest, const FString& source);
struct FElem168;
void TArray168ResizeGrow(TArray<FElem168>* arr, int32 prevNum);
FTS_ConnectionData* CopyConnectionData(FTS_ConnectionData* dst, const FTS_ConnectionData* src);
void FMemoryFree(void* ptr);

namespace {
// The part of FTS_EntrenceData that is used here. The location is held as bits, because the game copies it in two parts.
struct FEntranceCopy
{
    double xy;
    int32 z;
    FString name;
    int32 actorIndex;
};
}

static inline void CopyEntrance(FEntranceCopy& to, const FTS_EntrenceData& from)
{
    double xy = *(const double*)&from.EntrenaceLoc;
    int32 z = *(const int32*)&from.EntrenaceLoc.Z;
    to.z = z;
    to.xy = xy;
    FStringCopyConstruct(&to.name, from.EntrenceName);
}

static inline void InitConnection(FTS_ConnectionData& conn)
{
    conn.ConnectionIndex = 0;
    conn.DugDistance = 0.0f;
    conn.MoneyForDig = 0.0f;
    conn.MoneySpend = 0.0f;
    conn.CurrentDigSpeedPerHour = 0.0f;
    conn.CurrentHourCost = 0.0f;
    conn.CurrentMeterCost = 0.0f;
    conn.CurrentWorkersWalkSpeed = 0.0f;
    conn.CurrentWorkDigTime = 0.0f;
    conn.CurrentDEASeekSpeedFactor = 0.0f;
    conn.CurrentWorkersEffieciency = 0.0f;
    conn.PayLog.Data = 0;
    conn.PayLog.Num = 0;
    conn.PayLog.Max = 0;
    conn.UpgradesLog.Data = 0;
    conn.UpgradesLog.Num = 0;
    conn.UpgradesLog.Max = 0;
    conn.RaidedCount = 0;
    conn.LastReportedProgress = 0.0f;
    conn.LastReportedRaidProgress = 0.0f;
    conn.BeeingRaided = false;
    conn.RaidedDistance = 0.0f;
    conn.RaidedPerc = 0.0f;
    conn.RaidedEntranceA = false;
    conn.RaidedEntranceB = false;
    conn.RaidTime = 0.0f;
    conn.DoubleRaidTime = 0.0f;
    conn.DoubleRaidProgress = 0.0f;
    conn.EndRaidTime = 0.0f;
    conn.RaidChainIndex = 0;
    conn.OldConnectionIndex = -1;
}

static inline float Distance(const FVector& a, const FVector& b)
{
    float x = b.X - a.X;
    float y = b.Y - a.Y;
    float z = b.Z - a.Z;
    return sqrtf(x * x + y * y + z * z);
}

static inline int32 AddConnection(TArray<FTS_ConnectionData>& list, const FTS_ConnectionData& conn)
{
    int32 i = list.Num++;
    if (list.Num > list.Max)
        TArray168ResizeGrow((TArray<FElem168>*)&list, i);
    CopyConnectionData(&list.Data[i], &conn);
    return i;
}

int32 ATS_Manager::CreateNewConnection(int32 indexA, int32 indexB)
{
    int32 foundIndex = -1;
    if (EntConnections.Num >= 1)
    {
        for (const FTS_ConnectionData& found : EntConnections)
        {
            if ((found.EntIndexA == indexA && found.EntIndexB == indexB) ||
                (found.EntIndexB == indexA && found.EntIndexA == indexB))
            {
                foundIndex = found.ConnectionIndex;
                break;
            }
        }
    }
    int32 result = foundIndex;
    if (foundIndex < 0)
    {
        bool validA = ValidateActorIndex(indexA);
        bool validB = ValidateActorIndex(indexB);
        if (validA == true && validB == true)
        {
            int32 dataA = TranslateActorToDataIndex(indexA);
            int32 dataB = TranslateActorToDataIndex(indexB);
            FEntranceCopy entranceA;
            CopyEntrance(entranceA, EntrencesData.Data[dataA]);
            FEntranceCopy entranceB;
            CopyEntrance(entranceB, EntrencesData.Data[dataB]);
            FTS_ConnectionData conn;
            InitConnection(conn);
            conn.CreationTime = GetCurrentGameTime();
            conn.BaseWorkersCount = BaseStartWorkers;
            conn.EntIndexA = indexA;
            conn.EntIndexB = indexB;
            conn.TotalDistance = Distance(*(const FVector*)&entranceA, *(const FVector*)&entranceB);
            conn.Done = false;
            result = AddConnection(EntConnections, conn);
            EntConnections.Data[result].ConnectionIndex = result;
            RecalcTunnelsRates();

            if (conn.UpgradesLog.Data)
                FMemoryFree(conn.UpgradesLog.Data);
            if (conn.PayLog.Data)
                FMemoryFree(conn.PayLog.Data);
            if (entranceB.name.Text.Data)
                FMemoryFree(entranceB.name.Text.Data);
            if (entranceA.name.Text.Data)
                FMemoryFree(entranceA.name.Text.Data);
        }
    }
    return result;
}
