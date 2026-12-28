// address: 0x14048f5e0
// name: ATS_Manager::StartDEARaid
// uses: TArrayFloatResizeGrow = 0x1402468e0
// uses: TArrayWCharResizeGrow = 0x1402380b0
// uses: FMemoryCopy = 0x1404d4ff0
// uses: FStringResize = 0x140246870
// uses: FMemoryMove = 0x141e3e34a
// uses: ATS_Manager::ValidateActorIndex = 0x140493dd0
// uses: ATS_Manager::TranslateActorToDataIndex = 0x140493300
// uses: ATS_Manager::PrintRaidMessage = 0x1404acc50
// uses: TArrayRaidLogResizeGrow = 0x14048ba90
// uses: ATS_Manager::LogRaidAction = 0x14047e2d0
// uses: ATS_Manager::ConnectionRaided = 0x140470be0
// uses: FMemoryFree = 0x1404ec100
#include "types/ATS_Manager.h"

void TArrayFloatResizeGrow(TArray<int32>* arr, int32 prevNum);
void TArrayWCharResizeGrow(TArray<wchar_t>* arr, int32 prevNum);
void* FMemoryCopy(void* dst, const wchar_t* src, int32 size);
void FStringResize(TArray<wchar_t>* arr, int32 newNum, int32 oldMax);
void* FMemoryMove(void* dst, const wchar_t* src, uint64 size);
void TArrayRaidLogResizeGrow(TArray<FTS_RaidLog>* arr, int32 prevNum);
void FMemoryFree(void* ptr);

static inline void AddRaidedEntrance(TArray<int32>* arr, int32 value)
{
    int32 index = arr->Num++;
    if (arr->Num > arr->Max)
    {
        TArrayFloatResizeGrow(arr, index);
    }
    arr->Data[index] = value;
}

static inline void InitUndefinedName(FString* name)
{
    name->Text.Data = 0;
    name->Text.Num = 11;
    name->Text.Max = 0;
    TArrayWCharResizeGrow(&name->Text, 0);
    FMemoryCopy(name->Text.Data, L"Undefinded", 22);
}

static inline void CopyFString(FString* dst, const FString* src)
{
    if (dst == src)
    {
        return;
    }
    int32 num = src->Text.Num;
    const wchar_t* data = src->Text.Data;
    int32 oldMax = dst->Text.Max;
    dst->Text.Num = num;
    if (num == 0 && oldMax == 0)
    {
        dst->Text.Max = 0;
        return;
    }
    FStringResize(&dst->Text, num, oldMax);
    FMemoryMove(dst->Text.Data, data, (uint64)num + (uint64)num);
}

static inline void AddStartRaidLog(TArray<FTS_RaidLog>* arr, float timestamp, int32 entranceIndex)
{
    int32 index = arr->Num;
    arr->Num = index + 1;
    if (arr->Num > arr->Max)
    {
        TArrayRaidLogResizeGrow(arr, index);
    }
    FTS_RaidLog* entry = &arr->Data[index];
    entry->Timestamp = timestamp;
    entry->TypeIndex = 2;
    entry->IndexA = entranceIndex;
    entry->IndexB = -1;
    entry->adtValue = 0.0f;
}

static inline void FreeFString(FString* name)
{
    if (name->Text.Data)
    {
        FMemoryFree(name->Text.Data);
    }
}

void ATS_Manager::StartDEARaid(int32 entranceIndex, int32 depth, float gameTime)
{
    for (const int32& raided : RaidedEntrances)
    {
        if (raided == entranceIndex)
        {
            return;
        }
    }

    AddRaidedEntrance(&RaidedEntrances, entranceIndex);

    FString entranceName;
    InitUndefinedName(&entranceName);
    if (ValidateActorIndex(entranceIndex) == true)
    {
        int32 dataIndex = TranslateActorToDataIndex(entranceIndex);
        CopyFString(&entranceName, &EntrencesData.Data[dataIndex].EntrenceName);
    }

    FString otherName;
    InitUndefinedName(&otherName);
    PrintRaidMessage(2, 0, entranceName, otherName);

    AddStartRaidLog(&RaidLog, gameTime, entranceIndex);

    bool startedAny = false;
    float maxEndRaidTime = 0.0f;
    if (EntConnections.Num >= 1)
    {
        for (FTS_ConnectionData& conn : EntConnections)
        {
            int32 entA = conn.EntIndexA;
            if (entA != entranceIndex && conn.EntIndexB != entranceIndex)
            {
                continue;
            }
            if (conn.BeeingRaided == false)
            {
                conn.BeeingRaided = true;
            }
            else if (conn.DoubleRaidTime > 0.0f)
            {
                continue;
            }

            int32 otherEntrance = conn.EntIndexB;
            int32 indexB = otherEntrance;
            bool otherAlreadyRaided;
            if (entA == entranceIndex)
            {
                if (conn.RaidedEntranceA == true)
                {
                    continue;
                }
                otherAlreadyRaided = conn.RaidedEntranceB == true;
                conn.RaidedEntranceA = true;
            }
            else
            {
                otherEntrance = entA;
                if (conn.RaidedEntranceB == true)
                {
                    continue;
                }
                otherAlreadyRaided = conn.RaidedEntranceA == true;
                conn.RaidedEntranceB = true;
            }

            if (conn.RaidChainIndex < depth - 1)
            {
                conn.RaidChainIndex = depth - 1;
            }

            if (otherAlreadyRaided == true)
            {
                conn.DoubleRaidTime = gameTime;
                conn.DoubleRaidProgress = conn.DugDistance / conn.TotalDistance;
            }
            else
            {
                LogRaidAction(gameTime, 3, conn.EntIndexA, indexB, (float)conn.ConnectionIndex);
            }

            bool done = conn.Done;
            if (done != true && !(0.0f < conn.DugDistance))
            {
                ConnectionRaided(conn.ConnectionIndex, gameTime, gameTime, depth);
                continue;
            }

            int32 seekCount = DEARaidSeekSpeed.Num;
            int32 speedIndex = raidDifficultyLevel;
            float seekSpeed;
            if (seekCount >= 1)
            {
                if (speedIndex >= seekCount)
                {
                    speedIndex = seekCount - 1;
                }
                seekSpeed = DEARaidSeekSpeed.Data[speedIndex];
            }
            else
            {
                seekSpeed = DEARaidSeekSpeedMetersPerGameHour;
            }
            seekSpeed = seekSpeed * conn.CurrentDEASeekSpeedFactor;
            startedAny = true;
            float endRaidTime = 0.01f;
            endRaidTime = endRaidTime / seekSpeed;
            endRaidTime = endRaidTime * conn.DugDistance;
            endRaidTime = endRaidTime + gameTime;

            if (otherAlreadyRaided == true)
            {
                if (done == true)
                {
                    float elapsed = gameTime - conn.RaidTime;
                    float remain = conn.EndRaidTime - conn.RaidTime;
                    remain -= elapsed;
                    conn.EndRaidTime = remain * 0.5f + gameTime;
                }
            }
            else
            {
                conn.RaidTime = gameTime;
                conn.EndRaidTime = endRaidTime;
                if (ValidateActorIndex(otherEntrance) == true)
                {
                    int32 dataIndex = TranslateActorToDataIndex(otherEntrance);
                    CopyFString(&otherName, &EntrencesData.Data[dataIndex].EntrenceName);
                }
                PrintRaidMessage(3, 0, entranceName, otherName);
            }
        }

        if (startedAny == true && HasCooldownLock == false)
        {
            HasCooldownLock = true;
        }
    }

    if (EntConnections.Num >= 1)
    {
        for (const FTS_ConnectionData& conn : EntConnections)
        {
            if (conn.BeeingRaided == true && conn.EndRaidTime > maxEndRaidTime)
            {
                maxEndRaidTime = conn.EndRaidTime;
            }
        }
    }
    LastEndRaidTime = maxEndRaidTime;

    FreeFString(&otherName);
    FreeFString(&entranceName);
}
