// address: 0x1404679e0
// name: UAirComponent_DeletingDestructorThunk
// this-adjusting thunk: subtracts 0x28 from `this` and tail-calls 0x140468180, which returns its `this`.
// uses: UAirComponent_DeletingDestructor = 0x140468180
// Several classes share this vtable entry.
#include "core.h"

void* UAirComponent_DeletingDestructor(void* ptr, uint32 freeIt);

void* UAirComponent_DeletingDestructorThunk(char* obj, uint32 freeIt)
{
    char*& ref = obj;
    ref -= 0x28;
    return UAirComponent_DeletingDestructor((void*)ref, freeIt);
}
