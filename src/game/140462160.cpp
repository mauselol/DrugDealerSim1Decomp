// address: 0x140462160
// name: ATrainRealSegment_Constructor
// uses: Unknown_141174200 = 0x141174200
// uses: VTable_141fa1968 = 0x141fa1968
// uses: Unknown_1405b4110 = 0x1405b4110
// uses: UStaticMeshComponent_StaticClass = 0x1418a2a40
// uses: ConstructSubobject = 0x1406ff620
// uses: Unknown_141193da0 = 0x141193da0
#include "types/ATrainRealSegment.h"

void* Unknown_141174200(void* self);
extern void* VTable_141fa1968[];
FName* Unknown_1405b4110(FName* outName, const char* name, int32 findType);
void* UStaticMeshComponent_StaticClass();
void* ConstructSubobject(void* outer, uint64 name, void* clsA, void* clsB, bool a, bool b, bool c);
void Unknown_141193da0(void* actor, void* component);

ATrainRealSegment* ATrainRealSegment_Constructor(ATrainRealSegment* self)
{
    uint8* p = (uint8*)self;
    Unknown_141174200(self);
    p[0x34] &= 0xfd;
    *(void**)p = VTable_141fa1968;
    self->weigth = 500.0f;
    self->loadWeigth = 0.0f;
    self->isCargo = false;
    self->hasEngine = false;
    self->enginePower = 1000.0f;
    self->backwardDirectionEngine = false;
    self->axleLength = 1700.0f;
    self->axleWide = 260.0f;
    self->modelLength = 2300.0f;
    self->modelWidth = 302.0f;
    self->lastAngle = 0.0f;
    FName tmp;
    uint64 name = *(uint64*)Unknown_1405b4110(&tmp, "TrainSegmentMesh", 1);
    void* cls = UStaticMeshComponent_StaticClass();
    self->TrainSegmentMesh = (class UStaticMeshComponent*)ConstructSubobject(self, name, cls, cls, true, false, false);
    Unknown_141193da0(self, self->TrainSegmentMesh);
    return self;
}
