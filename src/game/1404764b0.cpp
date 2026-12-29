// address: 0x1404764b0
// name: ATS_Manager_GetConnectionStates
// uses: ATS_Manager_GetConnectionStatesConst = 0x1404764d0
#include "types/ATS_Manager.h"

void* ATS_Manager_GetConnectionStatesConst(ATS_Manager*, void*);

void* ATS_Manager_GetConnectionStates(ATS_Manager* a1, void* a2)
{
    ATS_Manager_GetConnectionStatesConst(a1, a2);
    return a2;
}
