// address: 0x140471b30
// name: Unknown_140471b30
// attempt: 224 of 7215 bytes right, 93 of 1564 instructions match
// uses: Unknown_140470a70 = 0x140470a70
// uses: Unknown_140465cf0 = 0x140465cf0
// uses: DestroyEffectSetElements = 0x140465c80
// uses: FreeUpgradeIndex = 0x14043dea0
// uses: sub_140466a60 = 0x140466a60
// uses: Unknown_14045a650 = 0x14045a650
// uses: TArray8ResizeTo = 0x1403092a0
// uses: Unknown_14027e480 = 0x14027e480
// uses: FindFirstSetBit = 0x14023f060
// uses: Lerp = 0x140495e80
// uses: FMemory_Malloc = 0x1404f6660
// uses: FMemoryFree = 0x1404ec100
// uses: FMemoryMove = 0x141e3e34a
// uses: Unknown_14047b1a0Class::Unknown_14047b1a0 = 0x14047b1a0
// uses: Unknown_14047b1a0Class::Unknown_140477a40 = 0x140477a40
// uses: Unknown_14047b1a0Class::Unknown_1404778a0 = 0x1404778a0
// uses: sub_140479550 = 0x140479550
// uses: sub_14048fb30 = 0x14048fb30
// uses: sub_14048ff20 = 0x14048ff20
// uses: sub_14043d5f0 = 0x14043d5f0
// uses: sub_14045b150 = 0x14045b150
// uses: sub_14045c650 = 0x14045c650
// uses: sub_14045c940 = 0x14045c940
// uses: sub_14045dca0 = 0x14045dca0
// uses: sub_140752840 = 0x140752840
// uses: sub_141263450 = 0x141263450
// uses: gNextSingleton = 0x142dab208
// uses: ZeroVector = 0x142ddaac0
// uses: gCollisionParams_2b771b0 = 0x142b771b0
// uses: gCollisionParams_2fbbc00 = 0x142fbbc00
#include "types/UNextSingleton.h"
#include "types/FSetBitIterator.h"

struct FGridCell
{
    int32 Row;                  // 0x00
    int32 Col;                  // 0x04
    struct FGridTable* Table;   // 0x08
    uint8* SubCell;             // 0x10
    uint8 Set18[0x28];          // 0x18..0x40
};

struct FGridTable
{
    void* SubCache0;            // 0x00
    uint8 CopyBytes[0x18];      // 0x08..0x20
    FGridCell* Cells[81];       // 0x20..0x2a8
};

struct FGridController
{
    uint8* SubCache0;           // 0x00
    uint8* SubCache1;           // 0x08
    uint8* SubCache2;           // 0x10
    int32 GridSize;             // 0x18
    UNextSingleton* Owner;      // 0x20
    FGridTable* Table;          // 0x28
    int32 MaxCount;             // 0x30
    int32 CurCount;             // 0x34
    int32 CurActorCount;        // 0x38
};

struct FGridSet
{
    uint8* Data;
    int32 Num;
    int32 Max;
    FAllocationBits Flags;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    int32 InlineHash;
    int32 Pad3C;
    int32* SecondaryHash;
    int32 HashSize;
    int32 Pad4C;
};

struct FIntPair
{
    int32 Key;
    int32 Value;
    int32 HashNextId;
    int32 HashIndex;
};

struct Unknown_14047b1a0Class
{
    uint8 Data[0x50];
    void Unknown_14047b1a0(int32* outVal, const int32& key);
    void Unknown_140477a40(int32 key, int32 val);
    void Unknown_1404778a0(int32* outVal, const int32& key);
};

struct FActorPairEntry
{
    void* Actor;
    int32 Value;
    int32 HashNextId;
    int32 HashIndex;
};

struct FTripleInt
{
    int32 A;
    int32 B;
    int32 C;
};

void Unknown_140470a70(void* cell);
void Unknown_140465cf0(FSparseElements* set);
void DestroyEffectSetElements(void* elements);
void FreeUpgradeIndex(void* map);
void sub_140466a60(void* dst, const void* src);
void Unknown_14045a650(void* set, int32* outId, void** elem, bool* alreadyPresent);
void TArray8ResizeTo(void* arr, int32 newMax);
void Unknown_14027e480(void* arr, int32 prevNum);
void FindFirstSetBit(FSetBitIterator* it);
float Lerp(float from, float to, float amount);
void* FMemory_Malloc(uint64 size, uint32 alignment);
void FMemoryFree(void* memory);
void FMemoryMove(void* dst, const void* src, uint64 size);
void sub_140479550(void* map, int32 key, int32 val);
void sub_14048fb30(void* set, const void* other);
void sub_14048ff20(void* set, const void* other);
void sub_14043d5f0(void* set, void** elem);
void sub_14045b150(void* map, int32* outId, void* pair, bool* alreadyPresent);
void sub_14045c650(void* map, int32* outId, void* pair, bool* alreadyPresent);
void sub_14045c940(void* map, int32* outId, void* pair, bool* alreadyPresent);
void sub_14045dca0(void* map, int32 slack, int32 extra);
uint8* sub_140752840(void* hitResult);
bool sub_141263450(void* world, void* hitResult, const FVector* start, const FVector* end, int32 channel, const void* params, const void* responseParams);

extern "C" UNextSingleton* gNextSingleton;
extern "C" FVector ZeroVector;
extern "C" uint8 gCollisionParams_2b771b0;
extern "C" uint8 gCollisionParams_2fbbc00;

static inline void InitGridSet(FGridSet& s)
{
    s.Data = nullptr;
    s.Num = 0;
    s.Max = 0;
    s.Flags.SecondaryData = nullptr;
    s.Flags.NumBits = 0;
    s.Flags.MaxBits = 0;
    sub_14045dca0(&s.Max, 0, 0);
    s.InlineHash = -1;
    s.NumFreeIndices = 0;
    s.SecondaryHash = nullptr;
    s.HashSize = 0;
}

static inline void FreeGridSet(FGridSet& s)
{
    s.HashSize = 0;
    if (s.SecondaryHash)
        FMemoryFree(s.SecondaryHash);
    Unknown_140465cf0(reinterpret_cast<FSparseElements*>(&s));
    if (s.Flags.SecondaryData)
        FMemoryFree(s.Flags.SecondaryData);
    if (s.Data)
        FMemoryFree(s.Data);
}

static inline FVector GetActorPos(uint8* actor)
{
    uint8* root = *reinterpret_cast<uint8**>(actor + 0x158);
    if (root)
        return *reinterpret_cast<FVector*>(root + 0x190);
    return ZeroVector;
}

bool Unknown_140471b30(void* ctrlPtr)
{
    FGridController* ctrl = static_cast<FGridController*>(ctrlPtr);
    FGridTable* table = ctrl->Table;
    ctrl->CurCount = 0;

    struct FCopy24 { uint64 A, B, C; };
    *reinterpret_cast<FCopy24*>(table->CopyBytes) = *reinterpret_cast<FCopy24*>(table->SubCache0);

    int32 cellIdx = 0;
    for (int32 row = 0; row < 9; ++row)
    {
        for (int32 col = 0; col < 9; ++col)
        {
            FGridCell* cell = static_cast<FGridCell*>(FMemory_Malloc(0x40, 0));
            if (cell)
            {
                cell->Row = row;
                cell->Col = col;
            }
            table->Cells[cellIdx] = cell;
            cell->Table = table;
            Unknown_140470a70(table->Cells[cellIdx]);
            ++cellIdx;
        }
    }

    int32 gridSize = ctrl->GridSize;
    FGridSet setA, setB, setC, setD, setE, setF;
    InitGridSet(setA);
    InitGridSet(setB);
    InitGridSet(setC);
    InitGridSet(setD);
    InitGridSet(setE);
    InitGridSet(setF);

    int32 uniqueActorId = 0;

    // Pass 1: per-cell actor grouping & overlap sets
    for (int32 row = 0; row < gridSize; ++row)
    {
        for (int32 col = 0; col < gridSize; ++col)
        {
            int32 idx = row * 9 + col;
            uint8* subCell = *reinterpret_cast<uint8**>(ctrl->SubCache0 + idx * 8 + 0x78);
            int32 actorCount = *reinterpret_cast<int32*>(subCell + 0x20);
            ctrl->CurActorCount = actorCount;
            if (actorCount <= 0)
                continue;

            for (int32 a = 0; a < actorCount; ++a)
            {
                uint8** actors = *reinterpret_cast<uint8***>(subCell);
                uint8* actor = actors[a];
                FVector pos = GetActorPos(actor);

                FGridSet localSet;
                InitGridSet(localSet);
                TArray<uint8> flags;
                flags.Data = nullptr;
                flags.Num = 0;
                flags.Max = 0;

                int32 hitCount = 0;
                for (int32 nr = row - 1; nr <= row + 1; ++nr)
                {
                    for (int32 nc = col - 1; nc <= col + 1; ++nc)
                    {
                        if (nr < 0 || nr >= ctrl->GridSize || nc < 0 || nc >= ctrl->GridSize)
                            continue;
                        int32 nidx = nr * 9 + nc;
                        uint8* nSub = *reinterpret_cast<uint8**>(ctrl->SubCache0 + nidx * 8 + 0x78);
                        int32 nCount = *reinterpret_cast<int32*>(nSub + 0x20);
                        if (nCount <= 0)
                            continue;
                        TArray<void*> copied;
                        copied.Data = nullptr;
                        copied.Num = *reinterpret_cast<int32*>(nSub + 8);
                        copied.Max = 0;
                        if (copied.Num)
                        {
                            TArray8ResizeTo(&copied, copied.Num);
                            FMemoryMove(copied.Data, *reinterpret_cast<void**>(nSub), static_cast<uint64>(copied.Num) * 8);
                        }
                        for (int32 j = 0; j < *reinterpret_cast<int32*>(nSub + 0x20); ++j)
                        {
                            uint8* nActor = (*reinterpret_cast<uint8***>(nSub))[j];
                            int32 subIdx = (*reinterpret_cast<int32**>(nSub + 0x10))[j];
                            uint8* refObj = (*reinterpret_cast<uint8***>(ctrl->SubCache0 + 8))[subIdx];
                            FVector nPos = GetActorPos(nActor);
                            FVector endPos;
                            endPos.X = nPos.X + *reinterpret_cast<float*>(refObj + 0xc8);
                            endPos.Y = nPos.Y + *reinterpret_cast<float*>(refObj + 0xcc);
                            endPos.Z = nPos.Z + *reinterpret_cast<float*>(refObj + 0xd0);

                            uint8 hit[0x88] = {};
                            *reinterpret_cast<float*>(hit + 0x08) = 1.0f;
                            bool bHit = sub_141263450(gNextSingleton->loadData_0e0, hit, &pos, &endPos, 3, &gCollisionParams_2b771b0, &gCollisionParams_2fbbc00);
                            int32 prevNum = flags.Num++;
                            if (flags.Num > flags.Max)
                                Unknown_14027e480(&flags, prevNum);
                            flags.Data[prevNum] = bHit ? 1 : 0;
                            if (bHit)
                            {
                                uint8* hitActor = sub_140752840(hit + 0x68);
                                bool blocked = (hitActor[0x80] & 1) == 0;
                                flags.Data[prevNum] = blocked ? 1 : 0;
                                bHit = blocked;
                            }
                            if (!bHit)
                            {
                                ++hitCount;
                                int32 outId;
                                void* elem = nActor;
                                Unknown_14045a650(&localSet, &outId, &elem, nullptr);
                            }
                            else
                            {
                                uint8* hitActor = sub_140752840(hit + 0x68);
                                int32 outId;
                                void* elem = hitActor;
                                Unknown_14045a650(&setA, &outId, &elem, nullptr);
                            }
                        }
                        if (copied.Data)
                            FMemoryFree(copied.Data);
                    }
                }
                sub_14048ff20(&localSet, &setB);
                sub_140466a60(&setB, &localSet);
                sub_14048fb30(&setC, &localSet);
                if (flags.Data)
                    FMemoryFree(flags.Data);
                if (localSet.SecondaryHash)
                    FMemoryFree(localSet.SecondaryHash);
                DestroyEffectSetElements(&localSet);
                if (localSet.Flags.SecondaryData)
                    FMemoryFree(localSet.Flags.SecondaryData);
                if (localSet.Data)
                    FMemoryFree(localSet.Data);
            }
        }
    }

    // Pass 2: cross-cell index / lookup maps
    for (int32 row = 0; row < gridSize; ++row)
    {
        for (int32 col = 0; col < gridSize; ++col)
        {
            int32 idx = row * 9 + col;
            uint8* subCell = *reinterpret_cast<uint8**>(ctrl->SubCache0 + idx * 8 + 0x78);
            int32 n = *reinterpret_cast<int32*>(subCell + 0x20);
            if (n <= 0)
                continue;

            for (int32 a = 0; a < n; ++a)
            {
                uint8* actor = (*reinterpret_cast<uint8***>(subCell))[a];
                void* actorKey = *reinterpret_cast<void**>(actor + 0x18);
                int32 outVal = 0;
                Unknown_14047b1a0Class* mapObj = reinterpret_cast<Unknown_14047b1a0Class*>(&setD);
                mapObj->Unknown_14047b1a0(&outVal, uniqueActorId);
                mapObj->Unknown_140477a40(uniqueActorId, a);
                sub_140479550(&setE, uniqueActorId, col);

                FSetBitIterator bitIt = { 0, 0, &setA.Flags, ~0u, 0, 0 };
                FindFirstSetBit(&bitIt);
                while (bitIt.CurrentBitIndex < setA.Flags.NumBits)
                {
                    bitIt.UnvisitedBitMask &= ~bitIt.Mask;
                    FindFirstSetBit(&bitIt);
                }

                struct { void** Key; int32* Val; } p1 = { &actorKey, &uniqueActorId };
                int32 outId = 0;
                sub_14045b150(&setD, &outId, &p1, nullptr);
                sub_14045c940(&setE, &outId, &p1, nullptr);

                FTripleInt* triple = static_cast<FTripleInt*>(FMemory_Malloc(0xc, 0));
                if (triple)
                {
                    triple->A = row;
                    triple->B = col;
                    triple->C = a;
                }
                struct { int32* Key; FTripleInt** Val; } p2 = { &uniqueActorId, &triple };
                sub_14045c650(&setF, &outId, &p2, nullptr);
                ++uniqueActorId;

                void* elem = actor;
                sub_14043d5f0(&setB, &elem);
            }
        }
    }

    // Pass 3: finalize cell objects
    for (int32 row = 0; row < ctrl->GridSize; ++row)
    {
        for (int32 col = 0; col < ctrl->GridSize; ++col)
        {
            FGridCell* cell = table->Cells[row * 9 + col];
            for (int32 i = 0; i < ctrl->CurActorCount; ++i)
            {
                Unknown_14047b1a0Class* mapObj = reinterpret_cast<Unknown_14047b1a0Class*>(&setD);
                int32 v1 = 0;
                int32 v2 = 0;
                mapObj->Unknown_14047b1a0(&v1, i);
                mapObj->Unknown_140477a40(i, v1);
                mapObj->Unknown_14047b1a0(&v2, i);
                mapObj->Unknown_1404778a0(&v2, i);
                DestroyEffectSetElements(cell->Set18);
            }
        }
    }

    int32 maxC = ++ctrl->MaxCount;
    float fMax = static_cast<float>(maxC);
    float fUniq = static_cast<float>(uniqueActorId);
    float res = 0.0f;
    if (maxC > uniqueActorId)
    {
        if (fUniq > 0.0f)
        {
            if (fUniq >= 1.0f)
                res = fMax;
            else if (fMax != 0.0f)
                res = (fMax >= 0.0f) ? (res * fUniq) : Lerp(0.0f, fMax, 1.0f - fUniq);
        }
    }
    else
    {
        if (fMax > 0.0f)
        {
            if (fMax >= 1.0f)
                res = fUniq;
            else if (fUniq != 0.0f)
                res = (fUniq >= 0.0f) ? (res * fMax) : Lerp(0.0f, fUniq, 1.0f - fMax);
        }
    }
    ctrl->MaxCount = static_cast<int32>(res);

    FreeGridSet(setF);
    FreeUpgradeIndex(&setE);
    FreeGridSet(setB);
    FreeGridSet(setC);
    FreeGridSet(setA);
    FreeGridSet(setD);

    return true;
}
