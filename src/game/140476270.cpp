// address: 0x140476270
// name: ATS_Manager::Unknown_140476270
// uses: GEngine = 0x142fdd7b0
// uses: UNextSingletonStaticClass = 0x1404a27b0
// uses: IsValidLowLevelFast = 0x14073e880
// uses: ATimeProfile::NormalizeTime = 0x1404999d0
#include "types/ATS_Manager.h"
#include "types/UNextSingleton.h"
#include "types/AWorldTimeAndConditions.h"
#include "types/ATimeProfile.h"

struct FClassBaseChain
{
    FClassBaseChain** ClassBaseChainArray;
    int32 NumClassBasesInChainMinusOne;
};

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

extern FEngineBase* GEngine;
uint8* UNextSingletonStaticClass();
bool IsValidLowLevelFast(const void* obj);

static inline bool IsChildOf(const FUObjectBase* obj, const uint8* targetClass)
{
    const FClassBaseChain* objChain = (const FClassBaseChain*)(obj->ClassPrivate + 0x88);
    const FClassBaseChain* targetChain = (const FClassBaseChain*)(targetClass + 0x88);
    int32 numBases = targetChain->NumClassBasesInChainMinusOne;
    return numBases <= objChain->NumClassBasesInChainMinusOne && objChain->ClassBaseChainArray[numBases] == targetChain;
}

static const double DaysPerHour = 1.0 / 24.0;
static const double DaysPerMinute = DaysPerHour / 60.0;
static const double DaysPerSecond = DaysPerMinute / 60.0;

static inline double DayResult(UNextSingleton* singleton)
{
    if (singleton->worldAssigned == true && singleton->WTAC)
    {
        ATimeProfile* time = singleton->WTAC->timeProfileInstance;
        if (time)
        {
            time->NormalizeTime();
            double result = time->iHour * DaysPerHour;
            result += time->iDay;
            result += time->iMinute * DaysPerMinute;
            result += time->iSec * DaysPerSecond;
            return result;
        }
    }
    return 0.0;
}
double ATS_Manager::Unknown_140476270()
{
    FUObjectBase* obj = GEngine->GameSingleton;
    if (obj && IsChildOf(obj, UNextSingletonStaticClass()) && IsValidLowLevelFast(obj))
        return DayResult((UNextSingleton*)obj);
    return 0.0;
}
