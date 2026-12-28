// address: 0x1404650c0
// name: Unknown_1404650c0
// attempt: 369 of 383 bytes right, 71 of 73 instructions match
// The constructor of UNextSingleton: it calls UNextSingleton::InitSystemsActors on itself.
// uses: Unknown_14072dc20 = 0x14072dc20
// uses: VTable_141fa6c68 = 0x141fa6c68
// uses: UNextSingleton::InitSystemsActors = 0x14047c7a0
// uses: FMemory_Malloc = 0x1404f6660
#include "types/UNextSingleton.h"

void Unknown_14072dc20(void* self);
void* FMemory_Malloc(uint64 size, uint32 alignment);
extern uint64 VTable_141fa6c68;

// Allocated at +0x60: two counters, two pointers and two extreme points.
struct Unknown_1404650c0_Cache
{
    uint16 flags;
    int32 count;
    uint64 ab[2];
    uint8 unknown_18[0x8];
    double min[3];
    double max[3];
    uint8 unknown_50[0x2b0];
};

static inline void SetVector(double* v, double value)
{
    v[0] = value;
    v[1] = value;
    v[2] = value;
}

static inline Unknown_1404650c0_Cache* Init(Unknown_1404650c0_Cache* cache)
{
    cache->ab[0] = 0;
    cache->ab[1] = 0;
    SetVector(cache->min, 1000000.0);
    SetVector(cache->max, -1000000.0);
    cache->count = 0;
    cache->flags = 0;
    return cache;
}

static inline Unknown_1404650c0_Cache* NewCache()
{
    Unknown_1404650c0_Cache* cache = (Unknown_1404650c0_Cache*)FMemory_Malloc(sizeof(Unknown_1404650c0_Cache), 0);
    return cache ? Init(cache) : nullptr;
}
UNextSingleton* Unknown_1404650c0(UNextSingleton* self)
{
    Unknown_14072dc20(self);
    uint8* p = (uint8*)self;
    *(void**)p = &VTable_141fa6c68;
    void*& loadSlot = *(void**)(p + 0x60);
    loadSlot = 0;
    self->worldAssigned = false;
    self->isLoading = false;
    self->canSaveDependedInstancesInit = true;
    self->loadPerformed = false;
    self->HelpersList.Data = 0;
    self->HelpersList.Num = 0;
    self->HelpersList.Max = 0;
    self->MasterHelpers.Data = 0;
    self->MasterHelpers.Num = 0;
    self->MasterHelpers.Max = 0;
    self->WTACCounts.Data = 0;
    self->WTACCounts.Num = 0;
    self->WTACCounts.Max = 0;
    self->SAE = 0;
    self->SAEOperational = false;
    *(void**)(p + 0x40) = 0;
    *(void**)(p + 0x48) = 0;
    *(void**)(p + 0x50) = 0;
    *(void**)(p + 0x58) = 0;
    *(void**)(p + 0x70) = 0;
    *(void**)(p + 0x78) = 0;
    *(void**)(p + 0x80) = 0;
    *(void**)(p + 0x88) = 0;
    *(void**)(p + 0x98) = 0;
    *(void**)(p + 0xa0) = 0;
    self->TSManager = 0;
    self->callCount = 0;
    self->loadData_0e0 = 0;
    *(void**)(p + 0x118) = 0;
    self->loadDoneCalled = false;
    *(p + 0x125) = 1;
    self->debVal = 0;
    self->maxWorldRetries = 30;
    self->maxWTACRetries = 30;
    self->requireWTAC = true;
    self->hasWTAC = false;
    self->WTAC = 0;
    self->loadRequestCount = -1;
    self->nativeTimeRecover = false;
    self->worldRetryCount = 0;
    self->wtacRetryCount = 0;
    self->InitSystemsActors();
    self->loadCachePtr = NewCache();
    self->loadState_090 = 0;
    self->loadFlag_0a8 = false;
    self->loadFlag_0aa = false;
    self->loadFlag_0ac = false;
    return self;
}
