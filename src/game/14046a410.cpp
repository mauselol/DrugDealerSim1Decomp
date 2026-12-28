// address: 0x14046a410
// name: UCepWeatherComponent::InitIfReady
// The game has no name for this address. It runs pre-init Unknown_141273a20 on this, then,
// if the component is not yet inited (inited at 0x130) and has a root handler
// (rootHandler at 0x120), it forwards to UCepWeatherComponent::init as a tail call.
// The name is inferred from those known fields and the init target, not from the game.
// uses: Unknown_141273a20 = 0x141273a20
// uses: UCepWeatherComponent::init = 0x140496ec0
#include "types/UCepWeatherComponent.h"

void Unknown_141273a20(void* obj);

void UCepWeatherComponent::InitIfReady()
{
    Unknown_141273a20(this);
    if (!inited && rootHandler)
        return init();
}
