// address: 0x140461530
// name: ATS_Manager_Constructor
// attempt: 255 of 2523 bytes right, 125 of 552 instructions match
// uses: ResizeBitArray = 0x140245dd0
// uses: ResizeSetElements = 0x140246e60
// uses: FreeStringIntMap = 0x14029e4d0
// uses: Unknown_14045dca0 = 0x14045dca0
// uses: DestroySetElements = 0x140465c10
// uses: sub_140467110 = 0x140467110
// uses: sub_1404671f0 = 0x1404671f0
// uses: sub_1404674b0 = 0x1404674b0
// uses: FreeIntStringMap = 0x140474730
// uses: FMemoryFree = 0x1404ec100
// uses: Unknown_141174200 = 0x141174200
// uses: VTable_141fa7ab0 = 0x141fa7ab0
#include "types/ATS_Manager.h"

struct FSetLayout
{
    TArray<void> Elements;
    FAllocationBits Flags;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    int32 InlineHash;
    int32* SecondaryHash;
    int32 HashSize;
};

void* Unknown_141174200(void* self);
extern uint64 VTable_141fa7ab0;
void* sub_1404674b0(void* to, void* from);
void* sub_1404671f0(void* to, void* from);
FSparseElements& sub_140467110(FSparseElements& to, FSparseElements& from);
void FreeStringIntMap(void* map, int32 slack);
void FreeIntStringMap(void* map, int32 slack);
void ResizeSetElements(void* elements, int32 num);
void ResizeBitArray(FAllocationBits* bits, int32 prevMax);
void Unknown_14045dca0(FAllocationBits* bits, bool value, int32 numBits);
struct FSetElements
{
    uint8* Data;
    int32 Num;
    int32 Max;
    FAllocationBits Flags;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
};
void DestroySetElements(FSetElements* elements);
void FMemoryFree(void* ptr);

static __forceinline void InitSet(FSetLayout& s)
{
    s.Elements.Data = nullptr;
    s.Elements.Num = 0;
    s.Elements.Max = 0;
    s.Flags.SecondaryData = nullptr;
    s.Flags.NumBits = 0;
    s.Flags.MaxBits = 0;
    s.FirstFreeIndex = -1;
    s.NumFreeIndices = 0;
    s.SecondaryHash = nullptr;
    s.HashSize = 0;
}

static __forceinline void InitEmptySetWithInline(FSetLayout& s)
{
    uint64* inlineWords = reinterpret_cast<uint64*>(s.Flags.InlineData);
    inlineWords[0] = 0;
    inlineWords[1] = 0;
    s.InlineHash = 0;
    s.HashSize = 0;
    InitSet(s);
}

static __forceinline void MoveHash(FSetLayout& to, FSetLayout& from)
{
    if (!from.SecondaryHash)
        to.InlineHash = from.InlineHash;
    if (to.SecondaryHash)
        FMemoryFree(to.SecondaryHash);
    to.SecondaryHash = from.SecondaryHash;
    from.SecondaryHash = nullptr;
    to.HashSize = from.HashSize;
    from.HashSize = 0;
}

static __forceinline void ResetStringIntMap(FSetLayout& dst)
{
    FSetLayout empty;
    InitEmptySetWithInline(empty);
    if (&dst != &empty)
    {
        sub_1404674b0(&dst, &empty);
        MoveHash(dst, empty);
    }
    FreeStringIntMap(&empty, 0);
    if (empty.Flags.SecondaryData)
        FMemoryFree(empty.Flags.SecondaryData);
    if (empty.Elements.Data)
        FMemoryFree(empty.Elements.Data);
}

static __forceinline void ResetIntStringMap(FSetLayout& dst)
{
    FSetLayout empty;
    InitEmptySetWithInline(empty);
    if (&dst != &empty)
    {
        sub_1404671f0(&dst, &empty);
        MoveHash(dst, empty);
    }
    FreeIntStringMap(&empty, 0);
    if (empty.Flags.SecondaryData)
        FMemoryFree(empty.Flags.SecondaryData);
    if (empty.Elements.Data)
        FMemoryFree(empty.Elements.Data);
}

static __forceinline void ResetSimpleArray(void* arr)
{
    TArray<void>& dst = *reinterpret_cast<TArray<void>*>(arr);
    TArray<void> empty;
    if (&dst != &empty)
    {
        if (dst.Data)
            FMemoryFree(dst.Data);
        dst.Data = nullptr;
        dst.Num = 0;
        dst.Max = 0;
    }
}

ATS_Manager* ATS_Manager_Constructor(ATS_Manager* self)
{
    FSetLayout& entrances = *reinterpret_cast<FSetLayout*>(self->EntrancesIndex_raw);
    FSetLayout& entDataIndex = *reinterpret_cast<FSetLayout*>(self->EntDataIndex_raw);
    FSetLayout& reverseIndex = *reinterpret_cast<FSetLayout*>(self->EntrencesReverseIndex_raw);
    FSetLayout& mapUserEntrances = *reinterpret_cast<FSetLayout*>(self->MapUserEntrences_raw);
    FSetLayout& upgradesIndex = *reinterpret_cast<FSetLayout*>(self->UpgradesIndex_raw);
    TArray<FTS_EntrenceData>& entrencesData = self->EntrencesData;
    TArray<FTS_ConnectionData>& entConnections = self->EntConnections;
    TArray<FTS_ConnectionWorkUpgrade>& availableUpgrades = self->AvailableConnectionUpgrades;
    TArray<int32>& raidedEntrances = self->RaidedEntrances;

    Unknown_141174200(self);
    *reinterpret_cast<uint64**>(self) = &VTable_141fa7ab0;

    InitSet(entrances);
    InitSet(entDataIndex);
    InitSet(reverseIndex);
    InitSet(mapUserEntrances);
    InitSet(upgradesIndex);
    self->TempDebA = false;
    self->TempDebB = false;
    self->TempDebC = false;
    entrencesData.Num = 0;
    entrencesData.Data = nullptr;
    entrencesData.Max = 0;
    self->NextIndexGen = 0;
    self->raidDifficultyLevel = 0;
    raidedEntrances.Data = nullptr;
    raidedEntrances.Num = 0;
    raidedEntrances.Max = 0;
    self->InstanceReady = false;
    self->SaveSpace0.Data = nullptr;
    self->SaveSpace0.Num = 0;
    self->SaveSpace0.Max = 0;
    self->SaveSpace1.Data = nullptr;
    self->SaveSpace1.Num = 0;
    self->SaveSpace1.Max = 0;
    self->SaveSpace2.Data = nullptr;
    self->SaveSpace2.Num = 0;
    self->SaveSpace2.Max = 0;
    self->SaveSpace3.Data = nullptr;
    self->SaveSpace3.Num = 0;
    self->SaveSpace3.Max = 0;
    entConnections.Data = nullptr;
    entConnections.Num = 0;
    entConnections.Max = 0;
    availableUpgrades.Data = nullptr;
    availableUpgrades.Num = 0;
    availableUpgrades.Max = 0;

    self->PricePerHour = 50.0f;
    self->BaseStartWorkers = 2;
    self->BaseWorkersEffieciency = 1.0f;
    self->MeterDigBasePrice = 0.0f;
    self->MeterDigSpeedPerWorkerPerGameHour = 0.35f;
    self->DigTimeHours = 0.1f;
    self->MinDigTimeHoursAbsClamp = 0.01f;
    self->WorkersWalkBaseSpeedMetersPerGameHour = 1600.0f;
    reinterpret_cast<uint8*>(self)[0x34] |= 2;
    self->RespectWorkingHours = true;
    self->lastRecalcDay = -1.0;
    self->MinWorkersWalkSpeedAbsClamp = 160.0f;
    self->DugReportStepProgress = 0.1f;
    self->NewEntrencePrice = 5000.0f;
    self->EntranceRaidRecoveryPrice = 5000.0f;
    self->StartWorkingHour = 10.0f;
    self->EndWorkingHour = 19.0f;
    self->EntranceClass.Class = nullptr;
    self->DEARaidSeekSpeedMetersPerGameHour = 3200.0f;
    self->AfterRaidCoolDownHours = 0.5f;
    self->MinDEASeekSpeedAbsClamp = 1200.0f;
    self->DEARaidSeekBaseDeep = 1;
    self->DEARaidSeekDeep.Data = nullptr;
    self->DEARaidSeekDeep.Num = 0;
    self->DEARaidSeekDeep.Max = 0;
    self->DEARaidSeekSpeed.Data = nullptr;
    self->DEARaidSeekSpeed.Num = 0;
    self->DEARaidSeekSpeed.Max = 0;
    self->DEARaidReportStepProgress = 0.25f;
    self->RaidLog.Data = nullptr;
    self->RaidLog.Num = 0;
    self->RaidLog.Max = 0;
    self->workStartDayFraction = 0.0;
    self->workEndDayFraction = 0.0;
    self->fRDT = 0.0f;
    self->TempDigDistancePerc = 0.0f;
    self->LastMoneyTake = 0.0f;
    self->LastDugDistance = 0.0f;
    self->LastMoneyAmount = 0.0f;
    self->LastEndRaidTime = 0.0f;
    self->dugReportSteps.Data = nullptr;
    self->dugReportSteps.Num = 0;
    self->dugReportSteps.Max = 0;
    self->raidReportSteps.Data = nullptr;
    self->raidReportSteps.Num = 0;
    self->raidReportSteps.Max = 0;
    self->LastRaidConnectionLoss = 0;
    self->LastRaidEntrancesLoss = 0;
    self->LastRaidUpgradeLoss = 0;
    self->DebugDigSpeedFactor = 1.0f;
    self->StateRecalcMinTime = 2.0f;
    self->StateRecalcMinFrames = 60;
    self->NonCalcFrames = 0;
    self->NonCalcTime = 0.0f;
    self->TunnelsBeeingRaided = false;
    self->HasCooldownLock = false;
    self->RaidReported = false;
    self->ParallelMethodExecutionTest = 0;

    ResetStringIntMap(entrances);
    ResetIntStringMap(reverseIndex);

    {
        TArray<FTS_EntrenceData> empty;
        if (&entrencesData != &empty)
        {
            int32 count = static_cast<uint32>(entrencesData.Num);
            uint8* elem = reinterpret_cast<uint8*>(entrencesData.Data);
            if (count)
            {
                elem += 0x10;
                do
                {
                    if (*reinterpret_cast<void**>(elem))
                        FMemoryFree(*reinterpret_cast<void**>(elem));
                    elem += 0x28;
                    --count;
                } while (count);
            }
            if (entrencesData.Data)
                FMemoryFree(entrencesData.Data);
            entrencesData.Data = nullptr;
            entrencesData.Num = 0;
            entrencesData.Max = 0;
        }
    }

    {
        FSetLayout& dst = mapUserEntrances;
        FSetLayout empty;
        empty.Elements.Data = nullptr;
        empty.Elements.Num = 0;
        empty.Elements.Max = 0;
        empty.Flags.SecondaryData = nullptr;
        empty.Flags.NumBits = 0;
        empty.Flags.MaxBits = 0;
        empty.FirstFreeIndex = -1;
        empty.NumFreeIndices = 0;
        empty.SecondaryHash = nullptr;
        empty.HashSize = 0;
        if (&dst != &empty)
        {
            sub_140467110(reinterpret_cast<FSparseElements&>(dst), reinterpret_cast<FSparseElements&>(empty));
            MoveHash(dst, empty);
        }
        empty.Elements.Num = 0;
        if (empty.Elements.Max)
            ResizeSetElements(&empty, 0);
        empty.FirstFreeIndex = -1;
        empty.NumFreeIndices = 0;
        empty.Flags.NumBits = 0;
        if (empty.Flags.MaxBits)
        {
            empty.Flags.MaxBits = 0;
            ResizeBitArray(&empty.Flags, 0);
        }
        if (empty.Flags.SecondaryData)
            FMemoryFree(empty.Flags.SecondaryData);
        if (empty.Elements.Data)
            FMemoryFree(empty.Elements.Data);
    }

    {
        TArray<FTS_ConnectionData> empty;
        if (&entConnections != &empty)
        {
            int32 count = static_cast<uint32>(entConnections.Num);
            uint8* elem = reinterpret_cast<uint8*>(entConnections.Data);
            if (count)
            {
                elem += 0x40;
                do
                {
                    if (*reinterpret_cast<void**>(elem + 0x10))
                        FMemoryFree(*reinterpret_cast<void**>(elem + 0x10));
                    if (*reinterpret_cast<void**>(elem))
                        FMemoryFree(*reinterpret_cast<void**>(elem));
                    elem += 0xa8;
                    --count;
                } while (count);
            }
            if (entConnections.Data)
                FMemoryFree(entConnections.Data);
            entConnections.Data = nullptr;
            entConnections.Num = 0;
            entConnections.Max = 0;
        }
    }

    ResetStringIntMap(entDataIndex);

    {
        TArray<FTS_ConnectionWorkUpgrade> empty;
        if (&availableUpgrades != &empty)
        {
            uint32 count = static_cast<uint32>(availableUpgrades.Num);
            uint8* elem = reinterpret_cast<uint8*>(availableUpgrades.Data);
            if (count)
            {
                elem += 0xa0;
                do
                {
                    *reinterpret_cast<int32*>(elem + 8) = 0;
                    if (*reinterpret_cast<void**>(elem))
                        FMemoryFree(*reinterpret_cast<void**>(elem));
                    DestroySetElements(reinterpret_cast<FSetElements*>(elem - 0x40));
                    if (*reinterpret_cast<void**>(elem - 0x90))
                        FMemoryFree(*reinterpret_cast<void**>(elem - 0x90));
                    --count;
                    elem += 0xb0;
                } while (count);
            }
            if (availableUpgrades.Data)
                FMemoryFree(availableUpgrades.Data);
            availableUpgrades.Data = nullptr;
            availableUpgrades.Num = 0;
            availableUpgrades.Max = 0;
        }
    }

    {
        FSetLayout& dst = upgradesIndex;
        FSetLayout empty;
        empty.Elements.Data = nullptr;
        empty.Flags.InlineData[0] = 0;
        empty.Flags.InlineData[1] = 0;
        empty.Flags.InlineData[2] = 0;
        empty.Flags.InlineData[3] = 0;
        empty.Flags.SecondaryData = nullptr;
        empty.Flags.NumBits = 0;
        empty.Flags.MaxBits = 0;
        empty.InlineHash = 0;
        empty.HashSize = 0;
        empty.Elements.Num = 0;
        empty.Elements.Max = 0;
        Unknown_14045dca0(&empty.Flags, false, 0);
        empty.FirstFreeIndex = -1;
        empty.NumFreeIndices = 0;
        empty.SecondaryHash = nullptr;
        empty.HashSize = 0;
        if (&dst != &empty)
        {
            sub_140467110(reinterpret_cast<FSparseElements&>(dst), reinterpret_cast<FSparseElements&>(empty));
            MoveHash(dst, empty);
        }
        empty.Elements.Num = 0;
        if (empty.Elements.Max)
            ResizeSetElements(&empty, 0);
        empty.FirstFreeIndex = -1;
        empty.NumFreeIndices = 0;
        empty.Flags.NumBits = 0;
        if (empty.Flags.MaxBits)
        {
            empty.Flags.MaxBits = 0;
            ResizeBitArray(&empty.Flags, 0);
        }
        if (empty.Flags.SecondaryData)
            FMemoryFree(empty.Flags.SecondaryData);
        if (empty.Elements.Data)
            FMemoryFree(empty.Elements.Data);
    }

    ResetSimpleArray(&self->DEARaidSeekDeep);
    ResetSimpleArray(&self->DEARaidSeekSpeed);
    ResetSimpleArray(&self->dugReportSteps);
    ResetSimpleArray(&self->raidReportSteps);
    ResetSimpleArray(&self->SaveSpace0);
    ResetSimpleArray(&self->SaveSpace1);
    ResetSimpleArray(&self->SaveSpace2);
    ResetSimpleArray(&self->SaveSpace3);

    return self;
}
