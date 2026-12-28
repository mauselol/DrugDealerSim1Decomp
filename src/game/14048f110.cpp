// address: 0x14048f110
// name: ResetNextSingletonGlobal
// The name is ours, from an earlier solved file, not the game's.
// uses: GEngine = 0x142fdd7b0
// uses: gNextSingleton = 0x142dab208
// uses: UNextSingletonStaticClass = 0x1404a27b0
// uses: IsValidLowLevelFast = 0x14073e880
// uses: Unknown_0x142b771c2 = 0x142b771c2
// uses: Unknown_0x142b771c6 = 0x142b771c6
// uses: Unknown_0x142b771c8 = 0x142b771c8
// The globals at 0x142b771c2/0x142b771c6/0x142b771c8 are written directly but
// have no known name or owning class, so they are declared as separate Unknown
// globals. rbx->0x10 is an unnamed pointer field inside the GameSingleton object
// (FUObjectBase ends at 0x10), read through a byte offset with a comment.
#include "core.h"
#include "types/UNextSingleton.h"

struct FUObjectBase
{
    void* VTable;
    int32 ObjectFlags;
    int32 InternalIndex;
    uint8* ClassPrivate;
};

struct FEngineBase
{
    uint8 Padding[0x288];
    FUObjectBase* GameSingleton;
};

extern FEngineBase* GEngine;              // 0x142fdd7b0
extern UNextSingleton* gNextSingleton;    // 0x142dab208
extern uint8 Unknown_0x142b771c2;         // 0x142b771c2
extern uint8 Unknown_0x142b771c6;         // 0x142b771c6
extern int32 Unknown_0x142b771c8;         // 0x142b771c8

uint8* UNextSingletonStaticClass();       // 0x1404a27b0
bool IsValidLowLevelFast(const void* obj); // 0x14073e880

struct FStructBaseChain
{
    FStructBaseChain** Array;
    int32 Num;
};

static inline bool IsChildOf(const uint8* cls, const uint8* parent)
{
    const FStructBaseChain* a = (const FStructBaseChain*)(cls + 0x88);
    const FStructBaseChain* b = (const FStructBaseChain*)(parent + 0x88);
    return b->Num <= a->Num && a->Array[b->Num] == b;
}

void ResetNextSingletonGlobal()
{
    Unknown_0x142b771c8 = 1;
    Unknown_0x142b771c6 = 1;
    Unknown_0x142b771c2 = 0;

    uint8* obj = (uint8*)GEngine->GameSingleton;
    if (obj && IsChildOf(*(uint8**)(obj + 0x10), UNextSingletonStaticClass()))
    {
        gNextSingleton = !IsValidLowLevelFast(obj) ? nullptr : (UNextSingleton*)obj;
    }
    else
    {
        gNextSingleton = nullptr;
    }
}
