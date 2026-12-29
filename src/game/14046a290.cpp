// address: 0x14046a290
// name: ATriggeredDrugEffect_BeginPlay
// uses: Unknown_141178e40 = 0x141178e40
// Several classes share this vtable entry.
#include "core.h"

struct Unknown_14046a290_Object
{
    uint8 unknown_000[0x328];
    uint8 state_328;
    uint8 unknown_329[0xb];
    uint8 flag_334;
    uint8 flag_335;
    uint8 flag_336;
    uint8 unknown_337;
    int32 value_338;
    uint8 unknown_33c[0xc];
    float value_348;
    uint8 unknown_34c[0x60];
    int32 value_3ac;
    float value_3b0;
    uint8 flag_3b4;
    uint8 unknown_3b5[0xc3];
    int32 value_478;
    int32 value_47c;
    int32 value_480;
    int32 value_484;
    uint8 unknown_488[0x8];
    int32 value_490;
    int32 value_494;
    uint8 unknown_498[0x4];
    int32 value_49c;
    int32 value_4a0;
    uint8 flag_4a4;
};

void Unknown_141178e40(void* self);

void ATriggeredDrugEffect_BeginPlay(Unknown_14046a290_Object* self)
{
    Unknown_141178e40(self);
    self->state_328 = 0;
    self->value_3ac = 0;
    self->flag_3b4 = 0;
    self->value_3b0 = self->value_348 * -1.1f;
    self->flag_334 = 0;
    self->flag_335 = 0;
    self->flag_336 = 0;
    self->value_338 = 0;
    self->flag_4a4 = 0;
    self->value_478 = 0;
    self->value_47c = 0;
    self->value_480 = 0;
    self->value_484 = 0;
    self->value_490 = 0;
    self->value_494 = 0;
    self->value_49c = 0;
    self->value_4a0 = 0;
}
