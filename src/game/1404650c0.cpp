// address: 0x1404650c0
// name: UNextSingleton_Constructor
// The constructor of UNextSingleton: it calls UNextSingleton::InitSystemsActors on itself.
// uses: Unknown_14072dc20 = 0x14072dc20
// uses: VTable_141fa6c68 = 0x141fa6c68
// uses: UNextSingleton::InitSystemsActors = 0x14047c7a0
// uses: FMemory_Malloc = 0x1404f6660
#include "types/UNextSingleton.h"

void Unknown_14072dc20(void* self);
void* FMemory_Malloc(uint64 size, uint32 alignment);
extern uint64 VTable_141fa6c68;

// Starts inverted (minimum above maximum), so this looks like an empty bounding box. The names are a guess.
struct FLoadBounds
{
    double MinX;
    double MinY;
    double MinZ;
    double MaxX;
    double MaxY;
    double MaxZ;
};

// Only the part that is initialised here; the whole object is 0x300 bytes.
struct FLoadCacheData
{
    uint16 unknown_000;
    uint8 unknown_002[2];
    int32 unknown_004;
    TArray<uint8> unknown_008;
    uint8 unknown_018[0x8];
    FLoadBounds Bounds;
};

// TArray's default constructor. The order of the vtable store shows that the game's arrays were cleared by it.
template <typename T>
static inline void ConstructArray(TArray<T>* list)
{
    list->Data = 0;
    list->Num = 0;
    list->Max = 0;
}

static inline FLoadCacheData* CreateLoadCache()
{
    FLoadCacheData* cache = (FLoadCacheData*)FMemory_Malloc(0x300, 0);
    if (cache)
    {
        ConstructArray(&cache->unknown_008);
        FLoadBounds bounds;
        bounds.MinX = 1000000.0;
        bounds.MinY = 1000000.0;
        bounds.MinZ = 1000000.0;
        bounds.MaxX = -1000000.0;
        bounds.MaxY = -1000000.0;
        bounds.MaxZ = -1000000.0;
        cache->Bounds = bounds;
        cache->unknown_004 = 0;
        cache->unknown_000 = 0;
        return cache;
    }
    return 0;
}

UNextSingleton* UNextSingleton_Constructor(UNextSingleton* self)
{
    Unknown_14072dc20(self);
    // The parent UObject vtable is not exposed by the class header.
    *(void**)self = &VTable_141fa6c68;
    self->loadCachePtr = nullptr;
    ConstructArray(&self->HelpersList);
    ConstructArray(&self->MasterHelpers);
    ConstructArray(&self->WTACCounts);
    self->worldAssigned = false;
    self->isLoading = false;
    self->canSaveDependedInstancesInit = true;
    self->loadPerformed = false;
    self->SAE = 0;
    self->SAEOperational = false;
    self->systemsActors_040 = 0;
    self->systemsActors_048 = 0;
    self->systemsActors_050 = 0;
    self->systemsActors_058 = 0;
    // The types of the remaining private fields have not been identified.
    uint8* p = (uint8*)self;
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
    self->loadCachePtr = CreateLoadCache();
    self->loadState_090 = 0;
    self->loadFlag_0a8 = false;
    self->loadFlag_0aa = false;
    self->loadFlag_0ac = false;
    return self;
}
