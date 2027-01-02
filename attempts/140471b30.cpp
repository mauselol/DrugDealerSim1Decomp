// address: 0x140471b30
// name: sub_140471b30
// attempt: 803 of 7215 bytes right, 572 of 1564 instructions match
// uses: FindFirstSetBit = 0x14023f060
// uses: Unknown_14027e480 = 0x14027e480
// uses: TArray8ResizeTo = 0x1403092a0
// uses: Unknown_14043d5f0 = 0x14043d5f0
// uses: FreeUpgradeIndex = 0x14043dea0
// uses: Unknown_14045a650 = 0x14045a650
// uses: EmplaceNameIndex = 0x14045b150
// uses: EmplaceIndexCell = 0x14045c650
// uses: EmplaceIndexName = 0x14045c940
// uses: Unknown_14045dca0 = 0x14045dca0
// uses: DestroyEffectSetElements = 0x140465c80
// uses: Unknown_140465cf0 = 0x140465cf0
// uses: sub_140466a60 = 0x140466a60
// uses: Unknown_140470a70 = 0x140470a70
// uses: Unknown_14047b1a0Class::Unknown_1404778a0 = 0x1404778a0
// uses: Unknown_14047b1a0Class::Unknown_140477a40 = 0x140477a40
// uses: Unknown_140479550Class::Unknown_140479550 = 0x140479550
// uses: Unknown_14047b1a0Class::Unknown_14047b1a0 = 0x14047b1a0
// uses: Unknown_14048fb30 = 0x14048fb30
// uses: Unknown_14048ff20 = 0x14048ff20
// uses: Lerp = 0x140495e80
// uses: FMemoryFree = 0x1404ec100
// uses: FMemory_Malloc = 0x1404f6660
// uses: FWeakObjectPtr::Get = 0x140752840
// uses: UWorld::LineTraceSingleByChannel = 0x141263450
// uses: FMemoryMove = 0x141e3e34a
// uses: DefaultQueryParam = 0x142b771b0
// uses: gNextSingleton = 0x142dab208
// uses: ZeroVector = 0x142ddaac0
// uses: DefaultResponseParam = 0x142fbbc00
#include "types/UNextSingleton.h"
#include "types/FTriggeredEffectSet.h"
#include "types/FSetBitIterator.h"
#include <intrin.h>

// Unreal compares the two halves of a name as one 64-bit value, which also aligns map elements to 8 bytes.
union FNameKey
{
    struct
    {
        int32 Index;
        int32 Number;
    };
    uint64 Composite;
};

// A plain struct of floats on the stack would get a /GS cookie.
namespace {
struct FVectorValue
{
    float X, Y, Z;
    __forceinline FVectorValue() {}
    __forceinline FVectorValue(float x, float y, float z) : X(x), Y(y), Z(z) {}
    __forceinline FVectorValue(const FVector& v) : X(v.X), Y(v.Y), Z(v.Z) {}
    __forceinline operator const FVector&() const { return reinterpret_cast<const FVector&>(*this); }
    __forceinline FVectorValue operator+(const FVector& v) const { return FVectorValue(X + v.X, Y + v.Y, Z + v.Z); }
    __forceinline FVectorValue& operator+=(const FVector& v)
    {
        X += v.X;
        Y += v.Y;
        Z += v.Z;
        return *this;
    }
};
}

struct FTransform
{
    uint8 unknown_000[0x10];
    FVector Translation;
};

struct USceneComponent
{
    uint8 unknown_000[0x180];
    FTransform ComponentToWorld;                                // 0x180
};

struct AActor
{
    uint8 unknown_000[0x18];
    FNameKey Name;                                              // 0x018
    uint8 unknown_020[0x60];
    uint8 unknown_080 : 1;                                      // 0x080, set: the actor does not block the view
    uint8 unknown_081[0xd7];
    USceneComponent* RootComponent;                             // 0x158
};
static_assert(offsetof(AActor, RootComponent) == 0x158, "layout");

struct FWeakObjectPtr
{
    int32 ObjectIndex;
    int32 ObjectSerialNumber;

    void* Get() const;
};

extern "C" void* memset(void* dst, int value, uint64 size);

// Unreal 4.21's FHitResult.
struct FHitResult
{
    uint32 unknown_00;
    int32 FaceIndex;
    float Time;                                                 // 0x08
    float Distance;
    FVectorValue Location, ImpactPoint, Normal, ImpactNormal, TraceStart, TraceEnd;
    float PenetrationDepth;
    int32 Item;
    FWeakObjectPtr PhysMaterial;
    FWeakObjectPtr Actor;                                       // 0x68
    FWeakObjectPtr Component;
    FName BoneName, MyBoneName;

    __forceinline FHitResult()
    {
        memset(this, 0, sizeof(FHitResult));
        Time = 1.0f;
    }
};
static_assert(sizeof(FHitResult) == 0x88 && offsetof(FHitResult, Actor) == 0x68, "layout");

struct FCollisionQueryParams;
struct FCollisionResponseParams;

class UWorld
{
public:
    bool LineTraceSingleByChannel(FHitResult& hit, const FVector& start, const FVector& end, int32 channel,
                                  const FCollisionQueryParams& params, const FCollisionResponseParams& response) const;
};

void FindFirstSetBit(FSetBitIterator* it);
void Unknown_14027e480(void* array, int32 prevNum);        // grows an array of bytes
void TArray8ResizeTo(void* arr, int32 newNum, int32 oldMax);
void FreeUpgradeIndex(void* map);
void Unknown_14045a650(FTriggeredEffectSet* set, int32* outId, class ATriggeredDrugEffect* const* element, bool* alreadyInSet);
void Unknown_14045dca0(FAllocationBits* bits, bool value, int32 numBits);
void DestroyEffectSetElements(void* elements);
void Unknown_140465cf0(FSparseElements* set);
FTriggeredEffectSet* sub_140466a60(FTriggeredEffectSet* to, const FTriggeredEffectSet* from);
void Unknown_140470a70(void* self);
float Lerp(float from, float to, float amount);
void FMemoryFree(void* ptr);
void* FMemory_Malloc(uint64 size, uint32 alignment);
void* FMemoryMove(void* dst, const void* src, uint64 size);
extern const FCollisionQueryParams DefaultQueryParam;
extern const FCollisionResponseParams DefaultResponseParam;
extern UNextSingleton* gNextSingleton;
extern FVector ZeroVector;

// Unreal's containers, built up from the parts that have their own constructors.
struct FNewArray : TArray<void>
{
    __forceinline FNewArray()
    {
        Data = nullptr;
        Num = 0;
        Max = 0;
    }
};

void ResizeBitArray(FAllocationBits* bits, int32 prevMax);

static __forceinline void EmptyBits(FAllocationBits& bits, int32 expectedBits)
{
    bits.NumBits = 0;
    if (bits.MaxBits != expectedBits)
    {
        bits.MaxBits = expectedBits;
        ResizeBitArray(&bits, 0);
    }
}

// TBitArray's constructor clears the fields and then empties the array once more.
struct FNewBits : FAllocationBits
{
    __forceinline FNewBits()
    {
        SecondaryData = nullptr;
        NumBits = 0;
        MaxBits = 0;
        EmptyBits(*this, 0);
    }
};

// The compiler inlined TBitArray's constructor in some of the containers and calls it in the others.
struct FNewBitsByCall : FAllocationBits
{
    __forceinline FNewBitsByCall() { Unknown_14045dca0(this, false, 0); }
};

struct FNewBuckets : FSetHashBuckets
{
    __forceinline FNewBuckets() { Secondary = nullptr; }
};

template <class TBits> struct TNewSparse
{
    FNewArray Elements;
    TBits Flags;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    __forceinline TNewSparse() : FirstFreeIndex(-1), NumFreeIndices(0) {}
};

static __forceinline void FreeBuckets(FSetHashBuckets& hash)
{
    if (hash.Secondary)
        FMemoryFree(hash.Secondary);
}

// TSet<AActor*>. The functions it is passed to were first seen with sets of drug effects, hence their types.
struct FOwnedEffectSet
{
    TNewSparse<FNewBits> Sparse;
    FNewBuckets Hash;
    int32 HashSize;

    __forceinline FOwnedEffectSet() : HashSize(0) {}
    __forceinline FOwnedEffectSet(const FOwnedEffectSet& other) : HashSize(0)
    {
        sub_140466a60((FTriggeredEffectSet*)this, (const FTriggeredEffectSet*)&other);
    }
    __forceinline ~FOwnedEffectSet()
    {
        HashSize = 0;
        FreeBuckets(Hash);
        DestroyEffectSetElements(this);
    }
};

struct FOwnedEffectSetByCall
{
    TNewSparse<FNewBitsByCall> Sparse;
    FNewBuckets Hash;
    int32 HashSize;

    __forceinline FOwnedEffectSetByCall() : HashSize(0) {}
    __forceinline FOwnedEffectSetByCall(const FOwnedEffectSetByCall& other) : HashSize(0)
    {
        sub_140466a60((FTriggeredEffectSet*)this, (const FTriggeredEffectSet*)&other);
    }
    __forceinline ~FOwnedEffectSetByCall()
    {
        HashSize = 0;
        FreeBuckets(Hash);
        DestroyEffectSetElements(this);
    }
};
static_assert(sizeof(FOwnedEffectSet) == 0x50 && sizeof(FOwnedEffectSetByCall) == 0x50, "layout");

template <class TSet> static __forceinline void AddActor(TSet& set, AActor* const& actor)
{
    int32 id;
    Unknown_14045a650((FTriggeredEffectSet*)&set, &id, (class ATriggeredDrugEffect* const*)&actor, nullptr);
}

struct Unknown_14047b1a0Class
{
    bool Unknown_14047b1a0(int32 first, int32 second);
    bool Unknown_140477a40(int32 first, int32 second, bool fallback);
    FOwnedEffectSet Unknown_1404778a0(int32 first, int32 second, FOwnedEffectSet fallback);
};
struct FFlagLookup : Unknown_14047b1a0Class {};
struct FEffectLookup : Unknown_14047b1a0Class {};
void Unknown_14048ff20(FFlagLookup* lookup, int32 first, int32 second, bool value);
void Unknown_14048fb30(FEffectLookup* lookup, int32 first, int32 second, FTriggeredEffectSet effects);

struct Unknown_140479550Class
{
    FOwnedEffectSet Unknown_140479550(int32 index);
};

struct FGridSource
{
    uint8 unknown_000[0xc8];
    FVector offset;                                             // 0xc8
};

struct FGridCell
{
    TArray<AActor*> items;
    TArray<int32> values;                                       // 0x10, index of each item's source
    int32 count;                                                // 0x20
    uint8 unknown_24[0x1c];
    FFlagLookup* flags;                                         // 0x40
    FEffectLookup* sets;                                        // 0x48
};

struct FGrid
{
    bool ready, started;
    int32 count;
    TArray<FGridSource*> sources;                               // 0x08
    uint8 unknown_18[0x60];
    FGridCell* cells[9][9];                                     // 0x78
};
static_assert(sizeof(FGrid) == 0x300 && offsetof(FGrid, cells) == 0x78, "layout");

namespace {
struct FGridNodes;

struct FGridNode : Unknown_140479550Class
{
    int32 row, column;
    FGridNodes* owner;                                          // 0x08
    FGridCell* cell;                                            // 0x10
    uint8 unknown_18[0x18];
    FEffectLookup* sets;                                        // 0x30
    void* unknown_38;

    __forceinline FGridNode(int32 x, int32 y) : row(x), column(y) {}
    static __forceinline void* operator new(uint64 size) noexcept { return FMemory_Malloc(size, 0); }

    // The callee owns its by-value argument; its solved declaration uses the plain layout of the set.
    template <class TSet> __forceinline void StoreSet(int32 index, int32 kind, TSet set)
    {
        FEffectLookup* map = sets;
        ((void (*)(FEffectLookup*, int32, int32, TSet))Unknown_14048fb30)(map, index, kind, set);
    }

    // Unknown_140479550, which the compiler inlined once and called once.
    __forceinline FOwnedEffectSet SeenActors(int32 index)
    {
        FEffectLookup* map = sets;
        if (map->Unknown_14047b1a0(index, 10))
            return map->Unknown_1404778a0(index, 10, FOwnedEffectSet());
        return FOwnedEffectSet();
    }
};
static_assert(sizeof(FGridNode) == 0x40, "layout");
}

struct FGridVisibility;

namespace {
struct FGridNodes
{
    FGridVisibility* owner;
    FGrid* gridA;                                               // 0x08
    FGrid* gridB;
    FGrid* gridC;
    FGridNode* nodes[9][9];                                     // 0x20

    __forceinline void CreateNodes();
};
static_assert(sizeof(FGridNodes) == 0x2a8, "layout");
}

struct FGridVisibility
{
    FGrid* gridA;
    FGrid* gridB;                                               // 0x08
    FGrid* gridC;
    int32 size;                                                 // 0x18
    UNextSingleton* owner;
    FGridNodes* nodes;                                          // 0x28
    int32 unknown_30;
    int32 unknown_34;
    int32 itemCount;                                            // 0x38
    FGridNode* node;                                            // 0x40
};
static_assert(sizeof(FGridVisibility) == 0x48, "layout");

__forceinline void FGridNodes::CreateNodes()
{
    gridA = owner->gridA;
    gridB = owner->gridB;
    gridC = owner->gridC;
    for (int32 x = 0; x < 9; ++x)
    {
        for (int32 y = 0; y < 9; ++y)
        {
            nodes[x][y] = new FGridNode(x, y);
            nodes[x][y]->owner = this;
            Unknown_140470a70(nodes[x][y]);
        }
    }
}

struct FGridPoint
{
    int32 x, y, index;
};

// Unreal's maps. Every element is a pair, the next element with the same hash and the hash itself.
namespace {
struct FSetElementId
{
    int32 Index;
    __forceinline FSetElementId() {}
    __forceinline FSetElementId(int32 i) : Index(i) {}
    __forceinline bool IsValidId() const { return Index != -1; }
};
}

struct FNameIndex
{
    FNameKey Key;
    int32 Value;
};

struct FNameIndexElement
{
    FNameIndex Pair;
    FSetElementId HashNextId;                                   // 0x10
    int32 HashIndex;
};

struct FNameIndexPair { const FNameKey* Key; const int32* Value; };
struct FIndexNamePair { const int32* Key; const FNameKey* Value; };
struct FIndexCellPair { const int32* Key; FGridPoint* const* Value; };
struct FIndexPair
{
    const int32* Key;
    const int32* Value;
};
struct FIndexMap;
void EmplaceNameIndex(void* map, int32* outId, const FNameIndexPair* pair, bool* alreadyInSet);
void EmplaceIndexCell(void* map, int32* outId, const FIndexCellPair* pair, bool* alreadyInSet);
void EmplaceIndexName(void* map, int32* outId, const FIndexNamePair* pair, bool* alreadyInSet);
void Unknown_14043d5f0(FIndexMap* map, int32* outId, const FIndexPair* pair, bool* alreadyInSet);

namespace {
struct FMapBase
{
    TNewSparse<FNewBitsByCall> Sparse;
    FNewBuckets Hash;
    int32 HashSize = 0;
};

// Maps with 24-byte elements.
struct FWideMap : FMapBase
{
    __forceinline ~FWideMap()
    {
        HashSize = 0;
        FreeBuckets(Hash);
        Unknown_140465cf0((FSparseElements*)&Sparse);
    }
};

struct FNameIndexMap : FWideMap
{
    __forceinline void Add(const FNameKey& key, const int32& value)
    {
        int32 id;
        FNameIndexPair pair = { &key, &value };
        EmplaceNameIndex(this, &id, &pair, nullptr);
    }
    __forceinline const FNameIndexElement& Element(FSetElementId id) const
    {
        return ((const FNameIndexElement*)Sparse.Elements.Data)[id.Index];
    }
    __forceinline const FSetElementId* GetAllocation() const
    {
        uint64 address = (uint64)Hash.Secondary;
        return (const FSetElementId*)(address | (-(int64)!address & (uint64)&Hash.Inline));
    }
    __forceinline FSetElementId FindId(FNameKey key) const
    {
        if (Sparse.Elements.Num - Sparse.NumFreeIndices)
        {
            for (FSetElementId id = GetAllocation()[(int64)(key.Index + key.Number) & (HashSize - 1)]; id.IsValidId();
                 id = Element(id).HashNextId)
                if (Element(id).Pair.Key.Composite == key.Composite)
                    return id;
        }
        return FSetElementId(-1);
    }
    __forceinline bool Contains(FNameKey key) const { return FindId(key).IsValidId(); }
    __forceinline const FNameIndex* Find(FNameKey key) const
    {
        FSetElementId id = FindId(key);
        return id.IsValidId() ? &Element(id).Pair : nullptr;
    }
    __forceinline const int32& operator[](FNameKey key) const { return Find(key)->Value; }
};

struct FIndexNameMap : FWideMap
{
    __forceinline void Add(const int32& key, const FNameKey& value)
    {
        int32 id;
        FIndexNamePair pair = { &key, &value };
        EmplaceIndexName(this, &id, &pair, nullptr);
    }
};

struct FIndexCellMap : FWideMap
{
    __forceinline void Add(const int32& key, FGridPoint* const& value)
    {
        int32 id;
        FIndexCellPair pair = { &key, &value };
        EmplaceIndexCell(this, &id, &pair, nullptr);
    }
};

struct FIndexCountMap : FMapBase
{
    __forceinline void Add(const int32& key, const int32& value)
    {
        int32 id;
        FIndexPair pair = { &key, &value };
        Unknown_14043d5f0((FIndexMap*)this, &id, &pair, nullptr);
    }
    __forceinline ~FIndexCountMap()
    {
        HashSize = 0;
        FreeBuckets(Hash);
        FreeUpgradeIndex(&Sparse);
    }
};

struct FOwnedBools : TArray<bool>
{
    __forceinline FOwnedBools()
    {
        Data = nullptr;
        Num = 0;
        Max = 0;
    }
    __forceinline ~FOwnedBools()
    {
        if (Data)
            FMemoryFree(Data);
    }
    __forceinline int32 Add(bool value)
    {
        int32 index = Num++;
        if (Num > Max)
            Unknown_14027e480(this, index);
        Data[index] = value;
        return index;
    }
};

struct FOwnedActors : TArray<AActor*>
{
    __forceinline FOwnedActors(const TArray<AActor*>& other)
    {
        int32 num = other.Num;
        AActor** source = other.Data;
        Data = nullptr;
        Num = num;
        if (num == 0)
        {
            Max = 0;
        }
        else
        {
            TArray8ResizeTo(this, num, 0);
            FMemoryMove(Data, source, (uint64)num * 8);
        }
    }
    __forceinline ~FOwnedActors()
    {
        if (Data)
            FMemoryFree(Data);
    }
};

}

struct FActorIterator
{
    const FOwnedEffectSet* Set;
    FSetBitIterator Bits;
};

static __forceinline FSetBitIterator MakeBitIterator(const FAllocationBits& flags, int32 start)
{
    FSetBitIterator it;
    it.WordIndex = start >> 5;
    it.Mask = 1u << (start & 31);
    it.Array = &flags;
    it.UnvisitedBitMask = ~0u << (start & 31);
    it.CurrentBitIndex = start;
    it.BaseBitIndex = start & ~31;
    if (it.CurrentBitIndex != it.Array->NumBits)
        FindFirstSetBit(&it);
    return it;
}

static __forceinline FActorIterator MakeIterator(const FOwnedEffectSet& set, int32 start)
{
    FActorIterator it;
    it.Bits = MakeBitIterator(set.Sparse.Flags, start);
    it.Set = &set;
    return it;
}

static __forceinline bool NotEqual(const FActorIterator& a, const FActorIterator& b)
{
    return !(a.Bits.CurrentBitIndex == b.Bits.CurrentBitIndex && a.Bits.Array == b.Bits.Array && a.Set == b.Set);
}

static __forceinline FVectorValue GetComponentLocation(const USceneComponent* component)
{
    __m128 v = _mm_loadu_ps(&component->ComponentToWorld.Translation.X);
    FVectorValue location;
    _mm_store_ss(&location.X, v);
    _mm_store_ss(&location.Y, _mm_shuffle_ps(v, v, 0x55));
    _mm_store_ss(&location.Z, _mm_shuffle_ps(v, v, 0xaa));
    return location;
}

static __forceinline FVectorValue GetActorLocation(const AActor* actor)
{
    return actor->RootComponent ? GetComponentLocation(actor->RootComponent)
                                : reinterpret_cast<const FVectorValue&>(ZeroVector);
}

static __forceinline FGridPoint* NewPoint(int32 x, int32 y, int32 index)
{
    FGridPoint* point = (FGridPoint*)FMemory_Malloc(sizeof(FGridPoint), 0);
    point->x = x;
    point->y = y;
    point->index = index;
    return point;
}

static __forceinline float InlineLerp(float from, float to, float amount)
{
    if (amount <= 0.0f) return from;
    if (amount >= 1.0f) return to;
    if (from == to) return from;
    if (from > to) return Lerp(to, from, 1.0f - amount);
    return from + (to - from) * amount;
}

bool sub_140471b30(FGridVisibility* grid)
{
    FGridNodes* nodes = grid->nodes;
    grid->unknown_34 = 0;
    nodes->CreateNodes();

    // For every actor of grid A, trace to the actors of grid B in the cells around it.
    for (int32 x = 0; x < grid->size; ++x)
    {
        for (int32 y = 0; y < grid->size; ++y)
        {
            grid->itemCount = grid->gridA->cells[x][y]->count;
            for (int32 i = 0; i < grid->itemCount; ++i)
            {
                FVectorValue location = GetActorLocation(grid->gridA->cells[x][y]->items.Data[i]);
                FGridNode* node = grid->nodes->nodes[x][y];
                FOwnedBools results;
                FOwnedEffectSetByCall seen;
                int32 seenCount = 0;
                FOwnedEffectSetByCall blockers;
                for (int32 nearX = x - 1; nearX <= x + 1; ++nearX)
                {
                    for (int32 nearY = y - 1; nearY <= y + 1; ++nearY)
                    {
                        if (nearX >= 0 && nearX < grid->size && nearY >= 0 && nearY < grid->size
                            && grid->gridB->cells[nearX][nearY]->count > 0)
                        {
                            // NOTE: the game copies the list and never reads the copy.
                            FOwnedActors actors = grid->gridB->cells[nearX][nearY]->items;
                            for (int32 j = 0; j < grid->gridB->cells[nearX][nearY]->count; ++j)
                            {
                                FHitResult hit;
                                const FGridCell* cell = grid->gridB->cells[nearX][nearY];
                                AActor* target = cell->items.Data[j];
                                const FGridSource* source = grid->gridB->sources.Data[cell->values.Data[j]];
                                FVectorValue end = FVectorValue(source->offset) + GetActorLocation(target);
                                FVectorValue start = location;
                                bool blocked = ((UWorld*)gNextSingleton->loadData_0e0)->LineTraceSingleByChannel(
                                    hit, start, end, 3, DefaultQueryParam, DefaultResponseParam);
                                int32 result = results.Add(blocked);
                                if (blocked == true)
                                {
                                    blocked = !((AActor*)hit.Actor.Get())->unknown_080;
                                    results.Data[result] = blocked;
                                }
                                if (!blocked)
                                {
                                    ++seenCount;
                                    AddActor(seen, target);
                                }
                                else
                                {
                                    target = (AActor*)hit.Actor.Get();
                                    AddActor(blockers, target);
                                }
                            }
                        }
                    }
                }
                if (seenCount == 0)
                {
                    Unknown_14048ff20(node->cell->flags, i, 10, false);
                }
                else
                {
                    Unknown_14048ff20(node->cell->flags, i, 10, true);
                    node->StoreSet<FOwnedEffectSetByCall>(i, 10, seen);
                    ++grid->unknown_34;
                }
                node->StoreSet<FOwnedEffectSet>(i, 11, reinterpret_cast<const FOwnedEffectSet&>(blockers));
            }
        }
    }

    FNameIndexMap seenTimes = FNameIndexMap();
    int32 seenTotal = 0;
    FNameIndexMap indices = FNameIndexMap();
    FIndexNameMap names = FIndexNameMap();
    FIndexCellMap points = FIndexCellMap();
    FIndexCountMap counts = FIndexCountMap();
    int32 nextIndex = 0;

    // Number the actors that were seen.
    for (int32 x = 0; x < grid->size; ++x)
    {
        for (int32 y = 0; y < grid->size; ++y)
        {
            grid->node = grid->nodes->nodes[x][y];
            FGridNode* node = grid->node;
            grid->itemCount = grid->gridA->cells[x][y]->count;
            if (grid->itemCount > 0)
            {
                for (int32 i = 0; i < grid->itemCount; ++i)
                {
                    FFlagLookup* flags = node->cell->flags;
                    if (flags->Unknown_14047b1a0(i, 10) == true && flags->Unknown_140477a40(i, 10, false) == true)
                    {
                        FOwnedEffectSet seen = node->Unknown_140479550(i);
                        if (seen.Sparse.Elements.Num - seen.Sparse.NumFreeIndices > 0)
                        {
                            FActorIterator it = MakeIterator(seen, 0);
                            FActorIterator end = MakeIterator(seen, seen.Sparse.Flags.NumBits);
                            for (; NotEqual(it, end); it.Bits.UnvisitedBitMask &= ~it.Bits.Mask, FindFirstSetBit(&it.Bits))
                            {
                                AActor* const& actor = *(AActor* const*)
                                    &((const FTriggeredEffectElement*)it.Set->Sparse.Elements.Data)[it.Bits.CurrentBitIndex].Effect;
                                seenTimes.Add(FNameKey(actor->Name), seenTotal);
                                ++seenTotal;
                                indices.Add(FNameKey(actor->Name), nextIndex);
                                names.Add(nextIndex, FNameKey(actor->Name));
                                FGridPoint* point = NewPoint(x, y, i);
                                points.Add(nextIndex, point);
                                ++nextIndex;
                            }
                        }
                    }
                    else
                    {
                        ++grid->unknown_30;
                    }
                }
            }
            else
            {
                ++grid->unknown_30;
            }
        }
    }

    // Spread from the numbered actors of grid B to their neighbours, at most three times.
    FNameIndexMap unused = FNameIndexMap();                     // the element type is a guess, only its size shows
    for (int32 pass = 0; pass < 3; ++pass)
    {
        int32 added = 0;
        for (int32 x = 0; x < grid->size; ++x)
        {
            for (int32 y = 0; y < grid->size; ++y)
            {
                FGridNode* node = grid->nodes->nodes[x][y];
                for (int32 i = 0; i < grid->gridB->cells[x][y]->count; ++i)
                {
                    const FGrid* gridB = grid->gridB;
                    AActor* actor = gridB->cells[x][y]->items.Data[i];
                    if (indices.Contains(actor->Name) && !node->cell->flags->Unknown_14047b1a0(i, 12))
                    {
                        FOwnedBools results;
                        FVectorValue location = GetActorLocation(actor);
                        location += gridB->sources.Data[gridB->cells[x][y]->values.Data[i]]->offset;
                        bool anySeen = false;
                        int32 seenCount = 0;
                        FOwnedEffectSet seen;
                        for (int32 nearX = x - 1; nearX <= x + 1; ++nearX)
                        {
                            for (int32 nearY = y - 1; nearY <= y + 1; ++nearY)
                            {
                                if (nearX >= 0 && nearX < grid->size && nearY >= 0 && nearY < grid->size
                                    && grid->gridB->cells[nearX][nearY]->count > 0)
                                {
                                    // NOTE: the game copies the list and never reads the copy.
                                    FOwnedActors actors = grid->gridB->cells[nearX][nearY]->items;
                                    for (int32 j = 0; j < grid->gridB->cells[nearX][nearY]->count; ++j)
                                    {
                                        FHitResult hit;
                                        AActor* other = grid->gridB->cells[nearX][nearY]->items.Data[j];
                                        if (other->Name.Composite != actor->Name.Composite)
                                        {
                                            if (!indices.Contains(other->Name))
                                            {
                                                indices.Add(FNameKey(other->Name), nextIndex);
                                                names.Add(nextIndex, FNameKey(other->Name));
                                                // NOTE: the game stores the cell of actor with the index of other.
                                                FGridPoint* point = NewPoint(x, y, j);
                                                points.Add(nextIndex, point);
                                                ++nextIndex;
                                                ++added;
                                            }
                                            const FGridSource* source =
                                                grid->gridB->sources.Data[grid->gridB->cells[nearX][nearY]->values.Data[j]];
                                            FVectorValue start = location;
                                            FVectorValue end = FVectorValue(source->offset) + GetActorLocation(other);
                                            bool blocked = ((UWorld*)gNextSingleton->loadData_0e0)->LineTraceSingleByChannel(
                                                hit, start, end, 3, DefaultQueryParam, DefaultResponseParam);
                                            int32 result = results.Add(blocked);
                                            if (blocked == true)
                                            {
                                                blocked = !((AActor*)hit.Actor.Get())->unknown_080;
                                                results.Data[result] = blocked;
                                            }
                                            if (!blocked)
                                            {
                                                ++seenCount;
                                                anySeen = true;
                                                AddActor(seen, other);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        int32 index = indices[actor->Name];
                        counts.Add(index, seenCount);
                        Unknown_14048ff20(node->cell->flags, i, 12, anySeen);
                        if (seenCount > 0)
                            node->StoreSet<FOwnedEffectSet>(i, 12, seen);
                    }
                }
            }
        }
        if (added == 0)
            break;
    }

    for (int32 x = 0; x < grid->size; ++x)
    {
        for (int32 y = 0; y < grid->size; ++y)
        {
            grid->itemCount = grid->gridA->cells[x][y]->count;
            FGridNode* node = grid->nodes->nodes[x][y];
            for (int32 i = 0; i < grid->itemCount; ++i)
            {
                // NOTE: the game fetches the set and does nothing with it.
                FFlagLookup* flags = node->cell->flags;
                if (flags->Unknown_14047b1a0(i, 10) == true && flags->Unknown_140477a40(i, 10, false) == true)
                    FOwnedEffectSet seen = node->SeenActors(i);
            }
        }
    }

    ++grid->unknown_30;
    if (grid->unknown_30 > nextIndex)
        grid->unknown_30 = (int32)InlineLerp(0.0f, (float)grid->unknown_30, (float)nextIndex);
    else
        grid->unknown_30 = (int32)InlineLerp(0.0f, (float)nextIndex, (float)grid->unknown_30);
    return true;
}
