// address: 0x14047e8d0
// name: Unknown_14047e8d0
// attempt: 827 of 832 bytes right, 196 of 201 instructions match
// uses: FNameToString = 0x1405cb260
// uses: StrihashDeprecated = 0x14023a210
// uses: FCString_Stricmp = 0x1402e0990
// uses: FStringEquals = 0x1404c2a40
// uses: MapEmplace = 0x140296b20
// uses: ZeroVector = 0x142ddaac0
// uses: TArrayFVectorResizeGrow = 0x1402cfe40
// uses: StaticMeshActorStaticClass = 0x14189e9c0
// uses: TArrayPointerResizeGrow = 0x1402ff420
// uses: FMemoryFree = 0x1404ec100
#include "types/FStringIntMap.h"
#include <intrin.h>

namespace {
struct FSetElementId
{
    int32 Index;
    __forceinline FSetElementId() {}
    __forceinline FSetElementId(int32 index) : Index(index) {}
    __forceinline bool IsValidId() const { return Index != -1; }
};
}

struct FClassBaseChain
{
    void** ClassBaseChainArray;
    int32 NumClassBasesInChainMinusOne;
};

struct UClassWithChain
{
    uint8 unknown_000[0x88];
    FClassBaseChain Chain;
};

struct FTransform
{
    uint8 unknown_000[0x10];
    FVector Translation;
};

struct USceneComponent
{
    uint8 unknown_000[0x180];
    FTransform ComponentToWorld;
};

struct FUObjectBase
{
    void* VTable;
    int32 ObjectFlags;
    int32 InternalIndex;
    uint8* ClassPrivate;
    FName NamePrivate;
    uint8 unknown_020[0x68];
    FClassBaseChain Chain;
    uint8 unknown_098[0xc0];
    USceneComponent* RootComponent;
};

struct AStaticMeshActor
{
    uint8 unknown_000[0x158];
    USceneComponent* RootComponent;
};

struct FStaticMeshIndex
{
    TArray<FString> Names;          // 0x00
    FStringIntMap Ids;              // 0x10
    TArray<void*> Others;           // 0x60
    TArray<void*> Matching;         // 0x70
    TArray<FVector> Positions;      // 0x80
    int32 NextId;                   // 0x90
    uint8 Split;                    // 0x94
    double MinX, MinY, MinZ;        // 0x98
    double MaxX, MaxY, MaxZ;        // 0xb0
};

struct FStringIntPair
{
    const FString* Key;
    const int32* Value;
};

FString* FNameToString(const FName* name, FString* outString);
uint32 StrihashDeprecated(const wchar_t* text);
int32 FCString_Stricmp(const wchar_t* a, const wchar_t* b);
bool FStringEquals(const FString& a, const FString& b, int32 mode);
void MapEmplace(FStringIntMap* map, FSetElementId* outId, const FStringIntPair& pair, bool* alreadyInSet);
extern FVector ZeroVector;
void TArrayFVectorResizeGrow(TArray<FVector>* arr, int32 prevNum);
uint8* StaticMeshActorStaticClass();
void TArrayPointerResizeGrow(TArray<void*>* arr, int32 prevNum);
void FMemoryFree(void* ptr);

static __forceinline const wchar_t* Chars(const FString& text)
{
    return text.Text.Num ? text.Text.Data : L"";
}

static __forceinline int32* GetAllocation(const FSetHashBuckets& hash)
{
    uint64 data = (uint64)hash.Secondary;
    return (int32*)(data | (-(int64)!data & (uint64)&hash.Inline));
}

static __forceinline FSetElementId FindId(const FStringIntMap& map, const FString& key)
{
    int32 numElements = map.Sparse.Elements.Num;
    if (numElements - map.Sparse.NumFreeIndices)
    {
        int32 hash;
        hash = StrihashDeprecated(Chars(key));
        for (FSetElementId id = GetAllocation(map.Hash)[hash & ((int64)map.HashSize - 1)];
             id.IsValidId(); id = map.Sparse.Elements.Data[id.Index].HashNextId)
        {
            int32 elementIndex = id.Index;
            const FString& other = map.Sparse.Elements.Data[elementIndex].Key;
            if (FCString_Stricmp(Chars(other), Chars(key)) == 0)
                return id;
        }
    }
    return FSetElementId(-1);
}

namespace {
struct FNameString : FString
{
    __forceinline FNameString(FName name) { FNameToString(&name, this); }
    __forceinline ~FNameString() { if (Text.Data) FMemoryFree(Text.Data); }
};
}

// A plain struct of floats on the stack would get a /GS cookie.
namespace {
struct FVectorValue
{
    float X, Y, Z;
    __forceinline FVectorValue() {}
    __forceinline FVectorValue(const FVector& v) : X(v.X), Y(v.Y), Z(v.Z) {}
    __forceinline operator const FVector&() const { return reinterpret_cast<const FVector&>(*this); }
};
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

static __forceinline bool IsA(const uint8* objClass, const uint8* targetClass)
{
    const FClassBaseChain& objChain = ((const UClassWithChain*)objClass)->Chain;
    const FClassBaseChain& targetChain = ((const UClassWithChain*)targetClass)->Chain;
    int32 numBases = targetChain.NumClassBasesInChainMinusOne;
    return numBases <= objChain.NumClassBasesInChainMinusOne && objChain.ClassBaseChainArray[numBases] == &targetChain;
}

static __forceinline void PushPointer(TArray<void*>& list, void* value)
{
    int32 index = list.Num++;
    if (list.Num > list.Max)
        TArrayPointerResizeGrow(&list, index);
    list.Data[index] = value;
}

static __forceinline void PushPosition(TArray<FVector>& list, const FVector& value)
{
    int32 index = list.Num++;
    if (list.Num > list.Max)
        TArrayFVectorResizeGrow(&list, index);
    list.Data[index] = value;
}

void Unknown_14047e8d0(FStaticMeshIndex* self, FUObjectBase* actor)
{
    FNameString text(actor->NamePrivate);
    if (!FindId(self->Ids, text).IsValidId())
    {
        bool found = false;
        for (int32 i = 0; i < self->Names.Num; ++i)
        {
            if (FStringEquals(text, self->Names.Data[i], 1) == true)
                found = true;
        }
        if (found == true)
        {
            int32 id = self->NextId++;
            FSetElementId added;
            MapEmplace(&self->Ids, &added, FStringIntPair{ &text, &id }, nullptr);

            USceneComponent* root = actor->RootComponent;
            FVectorValue location = root ? GetComponentLocation(root)
                                         : reinterpret_cast<const FVectorValue&>(ZeroVector);
            FVectorValue position = location;
            PushPosition(self->Positions, position);

            if (self->Split == 1)
            {
                actor = !IsA(actor->ClassPrivate, StaticMeshActorStaticClass()) ? nullptr : actor;
                PushPointer(self->Matching, actor);
            }
            else
            {
                PushPointer(self->Others, actor);
            }

            if ((double)position.X < self->MinX) self->MinX = (double)position.X;
            if ((double)position.Y < self->MinY) self->MinY = (double)position.Y;
            if ((double)position.Z < self->MinZ) self->MinZ = (double)position.Z;
            if ((double)position.X > self->MaxX) self->MaxX = (double)position.X;
            if ((double)position.Y > self->MaxY) self->MaxY = (double)position.Y;
            if ((double)position.Z > self->MaxZ) self->MaxZ = (double)position.Z;
        }
    }
}
