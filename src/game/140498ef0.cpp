// address: 0x140498ef0
// name: ATrainControllerCode::initOnWorld
#include "types/ATrainControllerCode.h"

struct FActorVTable
{
    void* unknown_000[0x140 / 8];
    void* (*GetWorld)(const void*);
};

float ATrainControllerCode::initOnWorld()
{
    FActorVTable* vtable = *(FActorVTable**)this;
    if (!vtable->GetWorld(this))
        return 0.0f;
    worldInitialized = true;
    return 1.0f;
}
