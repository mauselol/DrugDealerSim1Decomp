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
    uint8 unknown_039[0x7];
    void* systemsActors_040;                                    // 0x040
    void* systemsActors_048;                                    // 0x048
    void* systemsActors_050;                                    // 0x050
    void* systemsActors_058;                                    // 0x058
    void* loadCachePtr;                                         // 0x060
    bool gridReady;                                             // 0x068
    uint8 unknown_069[0x27];
    int32 loadState_090;                                        // 0x090
    uint8 unknown_094[0x14];
    bool loadFlag_0a8;                                          // 0x0a8
    bool loadFlag_0a9;                                          // 0x0a9
    bool loadFlag_0aa;                                          // 0x0aa
    uint8 unknown_0ab[0x1];
    bool loadFlag_0ac;                                          // 0x0ac
    uint8 unknown_0ad[0x1b];
    class AWorldTimeAndConditions* WTAC;                        // 0x0c8
    class ATS_Manager* TSManager;                               // 0x0d0
    int32 callCount;                                            // 0x0d8
    uint8 unknown_0dc[0x4];
    void* loadData_0e0;                                         // 0x0e0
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
    int32 loadRequestCount;                                     // 0x12c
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
static_assert(offsetof(UNextSingleton, systemsActors_040) == 0x40, "layout");
static_assert(offsetof(UNextSingleton, systemsActors_048) == 0x48, "layout");
static_assert(offsetof(UNextSingleton, systemsActors_050) == 0x50, "layout");
static_assert(offsetof(UNextSingleton, systemsActors_058) == 0x58, "layout");
static_assert(offsetof(UNextSingleton, loadCachePtr) == 0x60, "layout");
static_assert(offsetof(UNextSingleton, gridReady) == 0x68, "layout");
static_assert(offsetof(UNextSingleton, loadState_090) == 0x90, "layout");
static_assert(offsetof(UNextSingleton, loadFlag_0a8) == 0xa8, "layout");
static_assert(offsetof(UNextSingleton, loadFlag_0aa) == 0xaa, "layout");
static_assert(offsetof(UNextSingleton, loadFlag_0ac) == 0xac, "layout");
static_assert(offsetof(UNextSingleton, WTAC) == 0xc8, "layout");
static_assert(offsetof(UNextSingleton, TSManager) == 0xd0, "layout");
static_assert(offsetof(UNextSingleton, callCount) == 0xd8, "layout");
static_assert(offsetof(UNextSingleton, loadData_0e0) == 0xe0, "layout");
static_assert(offsetof(UNextSingleton, HelpersList) == 0xe8, "layout");
static_assert(offsetof(UNextSingleton, MasterHelpers) == 0xf8, "layout");
static_assert(offsetof(UNextSingleton, WTACCounts) == 0x108, "layout");
static_assert(offsetof(UNextSingleton, worldAssigned) == 0x120, "layout");
static_assert(offsetof(UNextSingleton, isLoading) == 0x121, "layout");
static_assert(offsetof(UNextSingleton, canSaveDependedInstancesInit) == 0x122, "layout");
static_assert(offsetof(UNextSingleton, loadPerformed) == 0x123, "layout");
static_assert(offsetof(UNextSingleton, loadDoneCalled) == 0x124, "layout");
static_assert(offsetof(UNextSingleton, debVal) == 0x128, "layout");
static_assert(offsetof(UNextSingleton, loadRequestCount) == 0x12c, "layout");
static_assert(offsetof(UNextSingleton, worldRetryCount) == 0x130, "layout");
static_assert(offsetof(UNextSingleton, maxWorldRetries) == 0x134, "layout");
static_assert(offsetof(UNextSingleton, wtacRetryCount) == 0x138, "layout");
static_assert(offsetof(UNextSingleton, maxWTACRetries) == 0x13c, "layout");
static_assert(offsetof(UNextSingleton, requireWTAC) == 0x140, "layout");
static_assert(offsetof(UNextSingleton, hasWTAC) == 0x141, "layout");
static_assert(offsetof(UNextSingleton, loadFlag_0a9) == 0xa9, "layout");
static_assert(sizeof(UNextSingleton) == 0x148, "layout");
