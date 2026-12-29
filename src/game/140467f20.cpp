// address: 0x140467f20
// name: ATS_Manager_DeletingDestructor
// uses: ATS_Manager_Destructor = 0x1404660f0
// uses: FMemoryFree = 0x1404ec100
#include "core.h"

void ATS_Manager_Destructor(void* ptr);
void FMemoryFree(void* ptr);

void* ATS_Manager_DeletingDestructor(void* ptr, uint32 freeIt)
{
    ATS_Manager_Destructor(ptr);
    if (freeIt & 1u)
    {
        FMemoryFree(ptr);
    }
    return ptr;
}
