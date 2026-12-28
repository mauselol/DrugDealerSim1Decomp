// address: 0x1404679e0
// name: Unknown_0x1404679e0
// attempt: 7 of 9 bytes right, 1 of 2 instructions match
// this-adjusting thunk: subtracts 0x28 from `this` and tail-calls 0x140468180, which returns its `this`.
// The class cannot be identified: there are no callers, and the target gives no class information.
// uses: ThunkTarget_140468180 = 0x140468180
#include "core.h"

void* ThunkTarget_140468180(void* obj, int32 flag);

void* Unknown_0x1404679e0(void* obj, int32 flag)
{
    return ThunkTarget_140468180((void*)((int64)obj - 0x28), flag);
}
