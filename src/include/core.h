#pragma once
// The few Unreal types the generated headers need.
#define offsetof(type, field) __builtin_offsetof(type, field)

typedef signed char int8;
typedef unsigned char uint8;
typedef short int16;
typedef unsigned short uint16;
typedef int int32;
typedef unsigned int uint32;
typedef long long int64;
typedef unsigned long long uint64;

template <class T> struct TArray {
    T* Data;
    int32 Num;
    int32 Max;
};

// For 'for (const T& x : list)'. Not members: the compiler keeps a public copy of those, which 'check' refuses.
template <class T> static inline T* begin(TArray<T>& a) { return a.Data; }
template <class T> static inline T* end(TArray<T>& a) { return a.Data + a.Num; }
template <class T> static inline const T* begin(const TArray<T>& a) { return a.Data; }
template <class T> static inline const T* end(const TArray<T>& a) { return a.Data + a.Num; }

template <class T> struct TSubclassOf {
    class UClass* Class;
};

struct FName {
    int32 Index;
    int32 Number;
};

struct FString {
    TArray<wchar_t> Text;
};

// Sparse arrays keep four words inline, and sets keep one inline hash bucket.
struct FAllocationBits {
    uint32 InlineData[4];
    uint32* SecondaryData;
    int32 NumBits;
    int32 MaxBits;
};

struct FSetHashBuckets {
    int32 Inline;
    int32* Secondary;
};

template <class T> struct TSparseStorage {
    TArray<T> Elements;
    FAllocationBits Flags;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
};

// The move helper transfers ownership without reading any elements.
struct FSparseElements {
    TArray<void> Elements;
    FAllocationBits Flags;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
};

static_assert(sizeof(FAllocationBits) == 0x20 && alignof(FAllocationBits) == 8);
static_assert(offsetof(FAllocationBits, SecondaryData) == 0x10 && offsetof(FAllocationBits, NumBits) == 0x18);
static_assert(offsetof(FAllocationBits, MaxBits) == 0x1c);
static_assert(sizeof(FSetHashBuckets) == 0x10 && alignof(FSetHashBuckets) == 8);
static_assert(offsetof(FSetHashBuckets, Secondary) == 8);
static_assert(sizeof(FSparseElements) == 0x38 && alignof(FSparseElements) == 8);
static_assert(offsetof(FSparseElements, Elements) == 0 && offsetof(FSparseElements, Flags) == 0x10);
static_assert(offsetof(FSparseElements, FirstFreeIndex) == 0x30 && offsetof(FSparseElements, NumFreeIndices) == 0x34);

struct FVector {
    float X, Y, Z;
};

struct FRotator {
    float Pitch, Yaw, Roll;
};

struct FLinearColor {
    float R, G, B, A;
};

struct FIntSetElement {
    int32 Value;
    int32 NextId;
    int32 HashIndex;
};

static_assert(sizeof(FIntSetElement) == 12 && alignof(FIntSetElement) == 4);
static_assert(offsetof(FIntSetElement, NextId) == 4 && offsetof(FIntSetElement, HashIndex) == 8);

struct FStringIntEntry {
    FString Key;
    int32 Value;
    // The pair is aligned to eight bytes; the lookup follows the link at 0x18.
    uint8 unknown_14[4];
    int32 HashNextId;
    int32 HashIndex;
};

static_assert(sizeof(FStringIntEntry) == 0x20 && alignof(FStringIntEntry) == 8);
static_assert(offsetof(FStringIntEntry, Value) == 0x10 && offsetof(FStringIntEntry, HashNextId) == 0x18);
static_assert(offsetof(FStringIntEntry, HashIndex) == 0x1c);

struct FTriggeredEffectElement {
    class ATriggeredDrugEffect* Effect;
    int32 HashNextId;
    int32 HashIndex;
};

static_assert(sizeof(FTriggeredEffectElement) == 16 && alignof(FTriggeredEffectElement) == 8);
static_assert(offsetof(FTriggeredEffectElement, HashNextId) == 8 && offsetof(FTriggeredEffectElement, HashIndex) == 12);
