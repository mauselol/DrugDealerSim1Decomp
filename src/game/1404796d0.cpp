// address: 0x1404796d0
// name: ASubstancesAndEffects::GetTriggeredEffectsByIndex
// Copies the triggered effects set of the substance with this index (1 to 11); any other index empties it.
// uses: sub_140466a60 = 0x140466a60
// uses: sub_140467110 = 0x140467110
// uses: ResizeSetElements = 0x140246e60
// uses: ResizeBitArray = 0x140245dd0
// uses: FMemoryFree = 0x1404ec100
#include "types/ASubstancesAndEffects.h"

void ResizeSetElements(void* elements, int32 prevNum);
void ResizeBitArray(void* bits, int32 prevMax);
void FMemoryFree(void* ptr);

struct Unknown_EffectSetElements
{
    void* Data;
    int32 Num;
    int32 Max;
};

struct Unknown_EffectSetBits
{
    uint32 Inline[4];
    void* Secondary;
    int32 NumBits;
    int32 MaxBits;
};

struct Unknown_EffectSetHash
{
    int32 Inline;
    void* Secondary;
};

struct FTriggeredEffectSet
{
    Unknown_EffectSetElements Elements;     // 0x0
    Unknown_EffectSetBits Bits;             // 0x10
    int32 FirstFreeIndex;                   // 0x30
    int32 NumFreeIndices;                   // 0x34
    Unknown_EffectSetHash Hash;             // 0x38
    int32 HashSize;                         // 0x48
};

static __forceinline void Init(FTriggeredEffectSet& set)
{
    set.Elements.Data = 0;
    set.Elements.Num = 0;
    set.Elements.Max = 0;
    set.Bits.Secondary = 0;
    set.Bits.NumBits = 0;
    set.Bits.MaxBits = 0;
    set.FirstFreeIndex = -1;
    set.NumFreeIndices = 0;
    set.Hash.Secondary = 0;
    set.HashSize = 0;
}

static __forceinline void Destroy(FTriggeredEffectSet& set)
{
    set.HashSize = 0;
    if (set.Hash.Secondary)
        FMemoryFree(set.Hash.Secondary);
    set.Elements.Num = 0;
    if (set.Elements.Max != 0)
        ResizeSetElements(&set.Elements, 0);
    set.FirstFreeIndex = -1;
    set.NumFreeIndices = 0;
    set.Bits.NumBits = 0;
    if (set.Bits.MaxBits != 0)
    {
        set.Bits.MaxBits = 0;
        ResizeBitArray(&set.Bits, 0);
    }
    if (set.Bits.Secondary)
        FMemoryFree(set.Bits.Secondary);
    if (set.Elements.Data)
        FMemoryFree(set.Elements.Data);
}

void sub_140466a60(FTriggeredEffectSet* to, const void* from);
void sub_140467110(FTriggeredEffectSet* to, FTriggeredEffectSet* from);

static __forceinline void MoveHash(Unknown_EffectSetHash& to, Unknown_EffectSetHash& from)
{
    void* heap = from.Secondary;
    if (!heap)
        to.Inline = from.Inline;
    if (to.Secondary)
        FMemoryFree(to.Secondary);
    to.Secondary = heap;
    from.Secondary = 0;
}

static __forceinline void MoveSet(FTriggeredEffectSet& to, FTriggeredEffectSet& from)
{
    if (&to != &from)
    {
        sub_140467110(&to, &from);
        MoveHash(to.Hash, from.Hash);
        to.HashSize = from.HashSize;
        from.HashSize = 0;
    }
}

void ASubstancesAndEffects::GetTriggeredEffectsByIndex(int32 index, FTriggeredEffectSet& out)
{
    switch (index)
    {
    case 1: sub_140466a60(&out, TDES_THC_raw); break;
    case 2: sub_140466a60(&out, TDES_THCSativa_raw); break;
    case 3: sub_140466a60(&out, TDES_Amfetamina_raw); break;
    case 4: sub_140466a60(&out, TDES_Metaamfetamina_raw); break;
    case 5: sub_140466a60(&out, TDES_MDMA_raw); break;
    case 6: sub_140466a60(&out, TDES_Ergolina_raw); break;
    case 7: sub_140466a60(&out, TDES_Tryptamina_raw); break;
    case 8: sub_140466a60(&out, TDES_Psylocybina_raw); break;
    case 9: sub_140466a60(&out, TDES_Alkaloid_raw); break;
    case 10: sub_140466a60(&out, TDES_Diamorfina_raw); break;
    case 11: sub_140466a60(&out, TDES_Piperydyna_raw); break;
    default:
    {
        FTriggeredEffectSet empty;
        Init(empty);
        MoveSet(out, empty);
        Destroy(empty);
    }
    }
}
