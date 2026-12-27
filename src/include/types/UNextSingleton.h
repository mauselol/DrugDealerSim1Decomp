#pragma once
// Known fields of UNextSingleton (Unreal parent: UObject). To name more, split an unknown_ block.
#include "core.h"

class UNextSingleton {
public:
    uint8 unknown_000[0x28];
    bool nativeTimeRecover;                                     // 0x028
    uint8 unknown_029[0x7];
    class ASubstancesAndEffects* SAE;                           // 0x030
    bool SAEOperational;                                        // 0x038
    uint8 unknown_039[0x8f];
    class AWorldTimeAndConditions* WTAC;                        // 0x0c8
    class ATS_Manager* TSManager;                               // 0x0d0
    int32 callCount;                                            // 0x0d8
    uint8 unknown_0dc[0x4];
    class UWorld* world;                                        // 0x0e0
    TArray<bool> HelpersList;                                   // 0x0e8
    TArray<bool> MasterHelpers;                                 // 0x0f8
    TArray<int32> WTACCounts;                                   // 0x108
    uint8 unknown_118[0x8];
    bool worldAssigned;                                         // 0x120
    bool isLoading;                                             // 0x121
    bool canSaveDependedInstancesInit;                          // 0x122
    bool loadPerformed;                                         // 0x123
    bool loadDoneCalled;                                        // 0x124
    uint8 unknown_125[0x3];
    int32 debVal;                                               // 0x128
    uint8 unknown_12c[0x4];
    int32 worldRetryCount;                                      // 0x130
    int32 maxWorldRetries;                                      // 0x134
    int32 wtacRetryCount;                                       // 0x138
    int32 maxWTACRetries;                                       // 0x13c
    bool requireWTAC;                                           // 0x140
    bool hasWTAC;                                               // 0x141
    uint8 unknown_142[0x6];

#include "methods/UNextSingleton.h"
};

static_assert(offsetof(UNextSingleton, nativeTimeRecover) == 0x28, "layout");
static_assert(offsetof(UNextSingleton, SAE) == 0x30, "layout");
static_assert(offsetof(UNextSingleton, SAEOperational) == 0x38, "layout");
static_assert(offsetof(UNextSingleton, WTAC) == 0xc8, "layout");
static_assert(offsetof(UNextSingleton, TSManager) == 0xd0, "layout");
static_assert(offsetof(UNextSingleton, callCount) == 0xd8, "layout");
static_assert(offsetof(UNextSingleton, world) == 0xe0, "layout");
static_assert(offsetof(UNextSingleton, HelpersList) == 0xe8, "layout");
static_assert(offsetof(UNextSingleton, MasterHelpers) == 0xf8, "layout");
static_assert(offsetof(UNextSingleton, WTACCounts) == 0x108, "layout");
static_assert(offsetof(UNextSingleton, worldAssigned) == 0x120, "layout");
static_assert(offsetof(UNextSingleton, isLoading) == 0x121, "layout");
static_assert(offsetof(UNextSingleton, canSaveDependedInstancesInit) == 0x122, "layout");
static_assert(offsetof(UNextSingleton, loadPerformed) == 0x123, "layout");
static_assert(offsetof(UNextSingleton, loadDoneCalled) == 0x124, "layout");
static_assert(offsetof(UNextSingleton, debVal) == 0x128, "layout");
static_assert(offsetof(UNextSingleton, worldRetryCount) == 0x130, "layout");
static_assert(offsetof(UNextSingleton, maxWorldRetries) == 0x134, "layout");
static_assert(offsetof(UNextSingleton, wtacRetryCount) == 0x138, "layout");
static_assert(offsetof(UNextSingleton, maxWTACRetries) == 0x13c, "layout");
static_assert(offsetof(UNextSingleton, requireWTAC) == 0x140, "layout");
static_assert(offsetof(UNextSingleton, hasWTAC) == 0x141, "layout");
static_assert(sizeof(UNextSingleton) == 0x148, "layout");
