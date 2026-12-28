// address: 0x1404699f0
// name: ATS_Manager::BeginPlay
// attempt: 315 of 1824 bytes right, 232 of 430 instructions match
// uses: Unknown_141178e40 = 0x141178e40
// uses: sub_1404674b0 = 0x1404674b0
// uses: sub_1404671f0 = 0x1404671f0
// uses: sub_140467110 = 0x140467110
// uses: FreeStringIntMap = 0x14029e4d0
// uses: FreeIntStringMap = 0x140474730
// uses: ResizeSetElements = 0x140246e60
// uses: ResizeBitArray = 0x140245dd0
// uses: FMemoryFree = 0x1404ec100
// uses: TArrayFloatResizeGrow = 0x1402468e0
// uses: ATS_Manager::RecalcTunnelsRates = 0x140487d50
// uses: ATS_Manager::CreateUpgradesIndex = 0x1404718e0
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

void Unknown_141178e40(void* self);
void* sub_1404674b0(void* to, void* from);
void* sub_1404671f0(void* to, void* from);
void* sub_140467110(void* to, void* from);
void FreeStringIntMap(void* map, int32 slack);
void FreeIntStringMap(void* map, int32 slack);
void ResizeSetElements(void* elements, int32 num);
void ResizeBitArray(FAllocationBits* bits, int32 prevMax);
void FMemoryFree(void* ptr);
void TArrayFloatResizeGrow(void* list, int32 index);

static __forceinline void InitEmptySet(FSetLayout& s)
{
    s.FirstFreeIndex = -1;
    s.NumFreeIndices = 0;
    s.HashSize = 0;
    s.Elements.Data = nullptr;
    s.Elements.Num = 0;
    s.Elements.Max = 0;
    s.Flags.InlineData[0] = 0;
    s.Flags.InlineData[1] = 0;
    s.Flags.InlineData[2] = 0;
    s.Flags.InlineData[3] = 0;
    s.Flags.SecondaryData = nullptr;
    s.Flags.NumBits = 0;
    s.Flags.MaxBits = 0;
    s.InlineHash = 0;
    s.SecondaryHash = nullptr;
}

static __forceinline void MoveHash(FSetLayout& to, FSetLayout& from)
{
    if (!from.SecondaryHash)
        to.InlineHash = from.InlineHash;
    if (to.SecondaryHash)
        FMemoryFree(to.SecondaryHash);
    to.SecondaryHash = from.SecondaryHash;
    to.HashSize = from.HashSize;
    from.SecondaryHash = nullptr;
    from.HashSize = 0;
}

static __forceinline void ResetStringIntMap(void* map)
{
    FSetLayout& dst = *reinterpret_cast<FSetLayout*>(map);
    FSetLayout empty;
    InitEmptySet(empty);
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

static __forceinline void ResetIntStringMap(void* map)
{
    FSetLayout& dst = *reinterpret_cast<FSetLayout*>(map);
    FSetLayout empty;
    InitEmptySet(empty);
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

static __forceinline void ResetTrivialSet(void* map)
{
    FSetLayout& dst = *reinterpret_cast<FSetLayout*>(map);
    FSetLayout empty;
    InitEmptySet(empty);
    if (&dst != &empty)
    {
        sub_140467110(&dst, &empty);
        MoveHash(dst, empty);
    }
    empty.Elements.Num = 0;
    if (empty.Elements.Max)
        ResizeSetElements(&empty, 0);
    empty.FirstFreeIndex = -1;
    empty.Flags.NumBits = 0;
    empty.NumFreeIndices = 0;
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

void ATS_Manager::BeginPlay()
{
    Unknown_141178e40(this);
    ResetStringIntMap(EntrancesIndex_raw);
    ResetIntStringMap(EntrencesReverseIndex_raw);

    {
        TArray<FTS_EntrenceData> empty;
        if (&EntrencesData != &empty)
        {
            uint32 count = static_cast<uint32>(EntrencesData.Num);
            uint8* elem = reinterpret_cast<uint8*>(EntrencesData.Data);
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
            if (EntrencesData.Data)
                FMemoryFree(EntrencesData.Data);
            EntrencesData.Data = nullptr;
            EntrencesData.Num = 0;
            EntrencesData.Max = 0;
        }
    }

    ResetTrivialSet(MapUserEntrences_raw);

    {
        TArray<FTS_ConnectionData> empty;
        if (&EntConnections != &empty)
        {
            uint32 count = static_cast<uint32>(EntConnections.Num);
            uint8* elem = reinterpret_cast<uint8*>(EntConnections.Data);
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
            if (EntConnections.Data)
                FMemoryFree(EntConnections.Data);
            EntConnections.Data = nullptr;
            EntConnections.Num = 0;
            EntConnections.Max = 0;
        }
    }

    ResetStringIntMap(EntDataIndex_raw);
    ResetTrivialSet(UpgradesIndex_raw);
    ResetSimpleArray(&dugReportSteps);
    ResetSimpleArray(&raidReportSteps);
    ResetSimpleArray(&RaidLog);
    ResetSimpleArray(&SaveSpace0);
    ResetSimpleArray(&SaveSpace1);
    ResetSimpleArray(&SaveSpace2);
    ResetSimpleArray(&SaveSpace3);

    lastRecalcDay = -1.0;
    RecalcTunnelsRates();
    workStartDayFraction = static_cast<double>(StartWorkingHour) * (1.0 / 24.0);
    workEndDayFraction = static_cast<double>(EndWorkingHour) * (1.0 / 24.0);
    CreateUpgradesIndex();

    if (DEARaidSeekDeep.Num <= 0)
    {
        int32 idx = DEARaidSeekDeep.Num;
        int32 newNum = idx + 1;
        DEARaidSeekDeep.Num = newNum;
        if (newNum > DEARaidSeekDeep.Max)
            TArrayFloatResizeGrow(&DEARaidSeekDeep, idx);
        DEARaidSeekDeep.Data[idx] = DEARaidSeekBaseDeep;
    }

    if (DEARaidSeekSpeed.Num <= 0)
    {
        int32 idx = DEARaidSeekSpeed.Num;
        int32 newNum = idx + 1;
        DEARaidSeekSpeed.Num = newNum;
        if (newNum > DEARaidSeekSpeed.Max)
            TArrayFloatResizeGrow(&DEARaidSeekSpeed, idx);
        DEARaidSeekSpeed.Data[idx] = DEARaidSeekSpeedMetersPerGameHour;
    }
}
