// address: 0x14048f110
// name: ResetNextSingletonGlobal
// attempt: 60 of 137 bytes right, 14 of 33 instructions match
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

void ResetNextSingletonGlobal()
{
    Unknown_0x142b771c8 = 1;
    Unknown_0x142b771c6 = 1;
    Unknown_0x142b771c2 = 0;

    uint8* rbx = (uint8*)GEngine->GameSingleton;
    if (rbx)
    {
        uint8* cls = UNextSingletonStaticClass();
        uint8* r8 = cls + 0x88;
        int32 targetCount = *(int32*)(cls + 0x90);
        uint8* field = *(uint8**)(rbx + 0x10);
        if (targetCount <= *(int32*)(field + 0x90))
        {
            void** array = *(void***)(field + 0x88);
            if (array[targetCount] == r8 && IsValidLowLevelFast(rbx))
            {
                gNextSingleton = (UNextSingleton*)rbx;
                return;
            }
        }
    }
    gNextSingleton = nullptr;
}
