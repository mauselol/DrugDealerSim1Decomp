// address: 0x140483740
// name: UNextSingleton::NoticeLoadRequest
// uses: FMemory_Malloc = 0x1404f6660
// uses: ResetNextSingletonGlobal = 0x14048f110
#include "types/UNextSingleton.h"

struct FLoadBounds
{
    double MinX;
    double MinY;
    double MinZ;
    double MaxX;
    double MaxY;
    double MaxZ;
};

struct FLoadCacheData
{
    uint16 Flag;
    uint8 Pad02[2];
    int32 Field04;
    TArray<uint8> Field08;
    uint64 Pad18;
    FLoadBounds Bounds;
};

void* FMemory_Malloc(uint64 size, uint32 alignment);
void ResetNextSingletonGlobal();

static inline FLoadCacheData* CreateLoadCache()
{
    FLoadCacheData* cache = (FLoadCacheData*)FMemory_Malloc(0x300, 0);
    if (cache)
    {
        cache->Field08.Data = 0;
        cache->Field08.Num = 0;
        cache->Field08.Max = 0;
        FLoadBounds bounds;
        bounds.MinX = 1000000.0;
        bounds.MinY = 1000000.0;
        bounds.MinZ = 1000000.0;
        bounds.MaxX = -1000000.0;
        bounds.MaxY = -1000000.0;
        bounds.MaxZ = -1000000.0;
        cache->Bounds = bounds;
        cache->Field04 = 0;
        cache->Flag = 0;
        return cache;
    }
    return 0;
}

void UNextSingleton::NoticeLoadRequest()
{
    loadRequestCount++;
    loadData_0e0 = 0;
    worldRetryCount = 0;
    wtacRetryCount = 0;
    isLoading = true;
    canSaveDependedInstancesInit = false;
    loadPerformed = false;
    loadDoneCalled = false;
    loadCachePtr = CreateLoadCache();
    loadState_090 = 0;
    loadFlag_0a8 = false;
    loadFlag_0aa = false;
    loadFlag_0ac = false;
    SAE = 0;
    SAEOperational = false;
    ResetNextSingletonGlobal();
}
