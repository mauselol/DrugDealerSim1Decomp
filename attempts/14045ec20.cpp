// address: 0x14045ec20
// name: ABU_ManagerActor_Constructor
// attempt: 502 of 634 bytes right, 152 of 165 instructions match
// A constructor: base constructor 0x141174200, then two maps and two arrays that are reset in the body.
// uses: Unknown_141174200 = 0x141174200
// uses: VTable_141fa30e0 = 0x141fa30e0
// uses: sub_1404674b0 = 0x1404674b0
// uses: sub_1404748d0 = 0x1404748d0
// uses: FreeStringIntMap = 0x14029e4d0
// uses: FMemoryFree = 0x1404ec100
#include "types/ABU_ManagerActor.h"

void* Unknown_141174200(void* this_ptr);
void sub_1404674b0(void* to, void* from);
void sub_1404748d0(void* map, int32 expected);
void FreeStringIntMap(void* map, int32 expected);
void FMemoryFree(void* ptr);
extern void* VTable_141fa30e0[];

// A map is a sparse array followed by its hash table. Each part has a default constructor so a
// value-initialized map is zeroed first and then its members are set up.
struct FMapElements
{
    void* Data;
    int32 Num;
    int32 Max;
    FMapElements() : Data(nullptr), Num(0), Max(0) {}
};

struct FMapFlags
{
    uint32 InlineBits[4];
    uint32* SecondaryBits;
    int32 NumBits;
    int32 MaxBits;
    FMapFlags() : SecondaryBits(nullptr), NumBits(0), MaxBits(0) {}
};

struct FMapFreeList
{
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    FMapFreeList() : FirstFreeIndex(-1), NumFreeIndices(0) {}
};

struct FMapHash
{
    int32 InlineHash;
    int32* Hash;
    int32 HashSize;
    FMapHash() : Hash(nullptr), HashSize(0) {}
};

struct FMap
{
    FMapElements Elements;
    FMapFlags Flags;
    FMapFreeList Free;
    FMapHash HashTable;
};

static __forceinline void InitMap(FMap& m)
{
    m.Elements.Data = nullptr;
    m.Elements.Num = 0;
    m.Elements.Max = 0;
    m.Flags.SecondaryBits = nullptr;
    m.Flags.NumBits = 0;
    m.Flags.MaxBits = 0;
    m.Free.FirstFreeIndex = -1;
    m.Free.NumFreeIndices = 0;
    m.HashTable.Hash = nullptr;
    m.HashTable.HashSize = 0;
}

template <class T>
static __forceinline void InitArray(TArray<T>& a)
{
    a.Data = nullptr;
    a.Num = 0;
    a.Max = 0;
}

template <class T>
static __forceinline void MoveArray(TArray<T>& to, TArray<T>& from)
{
    if (&to != &from)
    {
        if (to.Data)
            FMemoryFree(to.Data);
        to.Data = from.Data;
        to.Num = from.Num;
        to.Max = from.Max;
        InitArray(from);
    }
}

static __forceinline void MoveHash(FMapHash& to, FMapHash& from)
{
    if (!from.Hash)
        to.InlineHash = from.InlineHash;
    if (to.Hash)
        FMemoryFree(to.Hash);
    to.Hash = from.Hash;
    from.Hash = nullptr;
}

static __forceinline void Move(FMap& to, FMap& from)
{
    if (&to != &from)
    {
        sub_1404674b0(&to, &from);
        MoveHash(to.HashTable, from.HashTable);
        to.HashTable.HashSize = from.HashTable.HashSize;
    }
}

static __forceinline void Release(FMap& m)
{
    if (m.Flags.SecondaryBits)
        FMemoryFree(m.Flags.SecondaryBits);
    if (m.Elements.Data)
        FMemoryFree(m.Elements.Data);
}

void* ABU_ManagerActor_Constructor(void* this_ptr)
{
    ABU_ManagerActor* self = static_cast<ABU_ManagerActor*>(this_ptr);
    Unknown_141174200(this_ptr);
    FMap& map340 = *(FMap*)self->SeenUpgrades_raw;
    FMap& map3c0 = *(FMap*)self->LineNameIndex_raw;
    self->MainBuildingTargetPtr = nullptr;
    *(void**)self = VTable_141fa30e0;
    InitArray(self->UpgradeLines);
    InitMap(map340);
    InitArray(self->SaveSpace);
    self->HasMainLine = false;
    InitArray(self->MainLineName.Text);
    self->ReadyToUse = false;
    InitMap(map3c0);
    ((uint8*)this_ptr)[0x34] |= 2;   // AActor tick flags in the opaque prefix
    {
        TArray<ABU_UpgradeLineActor*> empty{};
        MoveArray(self->UpgradeLines, empty);
    }
    {
        FMap empty = FMap();
        Move(map3c0, empty);
        empty.HashTable.HashSize = 0;
        sub_1404748d0(&empty, 0);
        Release(empty);
    }
    {
        FMap empty = FMap();
        Move(map340, empty);
        empty.HashTable.HashSize = 0;
        FreeStringIntMap(&empty, 0);
        Release(empty);
    }
    {
        TArray<float> empty{};
        MoveArray(self->SaveSpace, empty);
    }
    return this_ptr;
}
