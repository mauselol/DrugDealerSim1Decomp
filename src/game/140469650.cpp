// address: 0x140469650
// name: Unknown_140469650
// uses: Unknown_141178e40 = 0x141178e40
#include "core.h"

// No name is known for this function and it has no callers, so its class cannot
// be identified; it is kept as Unknown_<address>. The parameter is an untyped
// pointer and the store at +0x328 is a bare offset (field 0x328 only matches
// someInt as int32 elsewhere, but this stores a qword and the class is unknown).
void Unknown_141178e40(void* context);

void Unknown_140469650(void* context)
{
    Unknown_141178e40(context);
    *(int32*)(static_cast<uint8*>(context) + 0x328) = 0;
    *(int32*)(static_cast<uint8*>(context) + 0x32c) = 0;
}
