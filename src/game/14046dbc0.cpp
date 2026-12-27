// address: 0x14046dbc0
// name: UShiroBlueprint::CanSaveDependedInstancesInit
// uses: UShiroBlueprint::GetSingleton = 0x1404794e0
#include "types/UShiroBlueprint.h"
#include "types/UNextSingleton.h"

bool UShiroBlueprint::CanSaveDependedInstancesInit()
{
    return GetSingleton()->canSaveDependedInstancesInit;
}
