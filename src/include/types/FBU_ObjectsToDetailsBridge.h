#pragma once
// Known fields of FBU_ObjectsToDetailsBridge. To name more, split an unknown_ block.
#include "core.h"

struct FBU_ObjectsToDetailsBridge {
public:
    uint8 TargetStaticMeshes_raw[0x50];  // TSet<AStaticMeshActor*>, 0x000
    uint8 UpgradeDetails_raw[0x50];  // TSet<ABU_UpgradeDetails*>, 0x050
};

static_assert(offsetof(FBU_ObjectsToDetailsBridge, TargetStaticMeshes_raw) == 0x0, "layout");
static_assert(offsetof(FBU_ObjectsToDetailsBridge, UpgradeDetails_raw) == 0x50, "layout");
static_assert(sizeof(FBU_ObjectsToDetailsBridge) == 0xa0, "layout");
