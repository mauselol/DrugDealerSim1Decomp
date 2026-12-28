// address: 0x140470910
// name: Unknown_140470910
// Puts a new object into its starting state: two empty lists, five sub-objects and the bounds.
// uses: FMemoryFree = 0x1404ec100
// uses: FMemory_Malloc = 0x1404f6660
// uses: Unknown_14045d3a0 = 0x14045d3a0
// uses: Unknown_14045d8f0 = 0x14045d8f0
// uses: Unknown_14045d640 = 0x14045d640
#include "core.h"

void FMemoryFree(void* ptr);
void* FMemory_Malloc(uint64 size, uint32 alignment);
void* Unknown_14045d3a0(void* object);
void* Unknown_14045d8f0(void* object);
void* Unknown_14045d640(void* object);

struct FUnknown_140470910
{
    TArray<int32> First;                                        // 0x00
    TArray<int32> Second;                                       // 0x10
    int32 Count;                                                // 0x20
    uint8 unknown_24[0xc];
    void* Third;                                                // 0x30
    void* Fourth;                                               // 0x38
    void* Fifth;                                                // 0x40
    void* Sixth;                                                // 0x48
    void* Seventh;                                              // 0x50
    uint8 unknown_58[0x30];
    float Position;                                             // 0x88
    int32 IndexX;                                               // 0x8c
    int32 IndexY;                                               // 0x90
    float Other;                                                // 0x94
    float Low;                                                  // 0x98
    uint8 unknown_9c[0x4];
    float High;                                                 // 0xa0
    float Bound;                                                // 0xa4
    float Zero;                                                 // 0xa8
    bool Flags[4];                                              // 0xac
};

static inline void Clear(TArray<int32>& list)
{
    TArray<int32> empty;
    empty.Data = nullptr;
    empty.Num = 0;
    empty.Max = 0;
    if (&list != &empty)
    {
        if (list.Data)
            FMemoryFree(list.Data);
        list.Data = empty.Data;
        list.Num = empty.Num;
        list.Max = empty.Max;
    }
}

static inline void* Create(void* (*construct)(void*))
{
    void* memory = FMemory_Malloc(0xc8, 0);
    return memory ? construct(memory) : nullptr;
}

void Unknown_140470910(FUnknown_140470910* object)
{
    Clear(object->First);
    Clear(object->Second);
    object->Count = 0;
    object->Low = 1000000.0f;
    object->High = -1000000.0f;
    object->Bound = 1000000.0f;
    object->Zero = 0.0f;
    object->IndexX = 0;
    object->IndexY = 0;
    object->Position = 0.0f;
    object->Other = 0.0f;
    object->Flags[0] = true;
    object->Flags[1] = true;
    object->Flags[2] = true;
    object->Flags[3] = true;
    object->Third = Create(Unknown_14045d3a0);
    object->Fifth = Create(Unknown_14045d3a0);
    object->Fourth = Create(Unknown_14045d3a0);
    object->Sixth = Create(Unknown_14045d8f0);
    object->Seventh = Create(Unknown_14045d640);
}
