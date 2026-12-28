#pragma once
// Known fields of ATS_TunnelEntrence (Unreal parent: AActor). To name more, split an unknown_ block.
#include "core.h"

class ATS_TunnelEntrence {
public:
    uint8 unknown_000[0x18];
    FName namePrivate;                                          // 0x018
    uint8 unknown_020[0x138];
    class USceneComponent* RootComponent;                        // 0x158
    uint8 unknown_160[0x1c8];
    int32 ManagerIndex;                                         // 0x328
    int32 ManagerDataIndex;                                     // 0x32c
    class ATS_Manager* ManagerPtr;                              // 0x330
    bool UserTunnel;                                            // 0x338
    bool StartGameManaged;                                      // 0x339
    uint8 unknown_33a[0x6];

#include "methods/ATS_TunnelEntrence.h"
};

static_assert(offsetof(ATS_TunnelEntrence, namePrivate) == 0x18, "layout");
static_assert(offsetof(ATS_TunnelEntrence, RootComponent) == 0x158, "layout");
static_assert(offsetof(ATS_TunnelEntrence, ManagerIndex) == 0x328, "layout");
static_assert(offsetof(ATS_TunnelEntrence, ManagerDataIndex) == 0x32c, "layout");
static_assert(offsetof(ATS_TunnelEntrence, ManagerPtr) == 0x330, "layout");
static_assert(offsetof(ATS_TunnelEntrence, UserTunnel) == 0x338, "layout");
static_assert(offsetof(ATS_TunnelEntrence, StartGameManaged) == 0x339, "layout");
static_assert(sizeof(ATS_TunnelEntrence) == 0x340, "layout");
