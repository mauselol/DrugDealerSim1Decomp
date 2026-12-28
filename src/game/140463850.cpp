// address: 0x140463850
// name: Unknown_140463850
// uses: FStringCopyConstruct = 0x14024f5d0
// uses: Unknown_14027e290 = 0x14027e290
// uses: Unknown_1402b00a0 = 0x1402b00a0
// uses: TArray8ResizeTo = 0x1403092a0
// uses: Unknown_14045a020 = 0x14045a020
// uses: TArray16ResizeTo = 0x14048b480
// uses: FMemoryMove = 0x141e3e34a
#include "core.h"

// 0x14045dd40 copies the engine's world contexts. Names follow the inferred UE layout.
struct FElem16 { uint64 a, b; };
struct FURL { uint64 unknown[14]; };
struct FWorldContext
{
    uint8 WorldType;
    alignas(8) uint8 field8;
    FURL PendingTravelURL;
    FElem16 field80;
    uint8 field90;
    uint64 field98, fieldA0, fieldA8;
    uint8 fieldB0, fieldB1;
    uint64 fieldB8, fieldC0, fieldC8;
    FString TravelURL;
    uint8 TravelType;
    FURL LastURL, LastRemoteURL;
    void* PendingNetGame;
    TArray<struct FFullyLoadedPackagesInfo> PackagesToFullyLoad;
    TArray<FName> LevelsToLoadForPendingMapChange;
    TArray<void*> LoadedLevelsForPendingMapChange;
    FString PendingMapChangeFailureDescription;
    uint32 flags;
    TArray<void*> ObjectReferencers;
    TArray<FElem16> PendingLevelStreamingStatusUpdates;
    void* GameViewport;
    void* OwningGameInstance;
    TArray<FElem16> ActiveNetDrivers;
    int32 PIEInstance;
    FString PIEPrefix;
    int32 field270;
    uint8 field274, field275;
    int32 field278;
    TArray<class UWorld**> ExternalReferences;
    UWorld* World;
};
static_assert(offsetof(FWorldContext, World) == 0x290, "layout");
static_assert(sizeof(FWorldContext) == 0x298, "layout");

void FStringCopyConstruct(FString* dest, const FString& source);
void Unknown_14027e290(void*, int32, int32);
void Unknown_1402b00a0(FURL*, const FURL&);
void TArray8ResizeTo(void*, int32, int32);
void Unknown_14045a020(void*, const void*, int32, int32, int32);
void TArray16ResizeTo(TArray<FElem16>*, int32, int32);
void* FMemoryMove(void* dst, const void* src, uint64 size);

template<class T, class Resize>
static inline void CopyElements(TArray<T>& dest, const TArray<T>& source, Resize resize)
{
    int32 count = source.Num;
    const T* data = source.Data;
    dest.Num = count;
    if (!count) dest.Max = 0;
    else
    {
        resize(&dest, count, 0);
        FMemoryMove(dest.Data, data, count * sizeof(T));
    }
}

template<class T, class Resize>
static inline void CopyArray(TArray<T>& dest, const TArray<T>& source, Resize resize)
{
    dest.Data = nullptr;
    CopyElements(dest, source, resize);
}

FWorldContext* Unknown_140463850(FWorldContext* dest, const FWorldContext& source)
{
    dest->WorldType = source.WorldType;
    dest->field8 = source.field8;
    Unknown_1402b00a0(&dest->PendingTravelURL, source.PendingTravelURL);
    dest->field80 = source.field80;
    dest->field90 = source.field90;
    dest->field98 = source.field98;
    dest->fieldA0 = source.fieldA0;
    dest->fieldA8 = source.fieldA8;
    dest->fieldB0 = source.fieldB0;
    dest->fieldB1 = source.fieldB1;
    dest->fieldB8 = source.fieldB8;
    dest->fieldC0 = source.fieldC0;
    dest->fieldC8 = source.fieldC8;
    FStringCopyConstruct(&dest->TravelURL, source.TravelURL);
    dest->TravelType = source.TravelType;
    Unknown_1402b00a0(&dest->LastURL, source.LastURL);
    Unknown_1402b00a0(&dest->LastRemoteURL, source.LastRemoteURL);
    dest->PendingNetGame = source.PendingNetGame;
    dest->PackagesToFullyLoad.Data = nullptr;
    Unknown_14045a020(&dest->PackagesToFullyLoad, source.PackagesToFullyLoad.Data, source.PackagesToFullyLoad.Num, 0, 0);
    CopyArray(dest->LevelsToLoadForPendingMapChange, source.LevelsToLoadForPendingMapChange, Unknown_14027e290);
    CopyArray(dest->LoadedLevelsForPendingMapChange, source.LoadedLevelsForPendingMapChange, TArray8ResizeTo);
    FStringCopyConstruct(&dest->PendingMapChangeFailureDescription, source.PendingMapChangeFailureDescription);
    // A bitfield assignment schedules the array initialization after the flag store.
    const uint32 flags = dest->flags;
    const uint32 changed = (flags ^ source.flags) & 1;
    dest->ObjectReferencers.Data = nullptr;
    dest->flags = flags ^ changed;
    CopyElements(dest->ObjectReferencers, source.ObjectReferencers, TArray8ResizeTo);
    CopyArray(dest->PendingLevelStreamingStatusUpdates, source.PendingLevelStreamingStatusUpdates, TArray16ResizeTo);
    dest->GameViewport = source.GameViewport;
    dest->OwningGameInstance = source.OwningGameInstance;
    dest->ActiveNetDrivers.Data = nullptr;
    int32 count = source.ActiveNetDrivers.Num;
    const FElem16* data = source.ActiveNetDrivers.Data;
    dest->ActiveNetDrivers.Num = count;
    if (!count) dest->ActiveNetDrivers.Max = 0;
    else
    {
        TArray16ResizeTo(&dest->ActiveNetDrivers, count, 0);
        FElem16* out = dest->ActiveNetDrivers.Data;
        do { *out++ = *data++; } while (--count);
    }
    dest->PIEInstance = source.PIEInstance;
    FStringCopyConstruct(&dest->PIEPrefix, source.PIEPrefix);
    dest->field270 = source.field270;
    dest->field274 = source.field274;
    dest->field275 = source.field275;
    dest->field278 = source.field278;
    CopyArray(dest->ExternalReferences, source.ExternalReferences, TArray8ResizeTo);
    dest->World = source.World;
    return dest;
}
