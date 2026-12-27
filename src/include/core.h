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

struct FVector {
    float X, Y, Z;
};

struct FRotator {
    float Pitch, Yaw, Roll;
};

struct FLinearColor {
    float R, G, B, A;
};
