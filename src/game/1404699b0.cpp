// address: 0x1404699b0
// name: Unknown_1404699b0
// uses: Unknown_141178e40 = 0x141178e40
#include "core.h"

// No name is known for this function and it has no callers, so its class cannot
// be identified; it is kept as Unknown_<address>. The parameter is an untyped
// pointer and the store at +0x328 is a bare offset (no class fits well enough
// to name it here).
void Unknown_141178e40(void* context);

void Unknown_1404699b0(void* context)
{
    Unknown_141178e40(context);
    *(uint32*)(static_cast<uint8*>(context) + 0x328) = 1;
}
