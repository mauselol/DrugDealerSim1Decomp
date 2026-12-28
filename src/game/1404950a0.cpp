// address: 0x1404950a0
// name: UNextSingleton::WTACRecover
// uses: AWorldTimeAndConditions::RecoverDataSnapshot = 0x140488030
#include "types/UNextSingleton.h"
#include "types/AWorldTimeAndConditions.h"

void UNextSingleton::WTACRecover()
{
    if (hasWTAC == true)
        WTAC->RecoverDataSnapshot(nativeTimeRecover);
}
