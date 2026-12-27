#pragma once
// Known fields of UEB_Perception (Unreal parent: UDrugsEffectsBase). To name more, split an unknown_ block.
#include "core.h"

class UEB_Perception {
public:
    uint8 unknown_000[0xf0];
    int32 innerType;                                            // 0x0f0
    int32 saveInnerPropertiesCount;                             // 0x0f4
    bool blockCancelEffect;                                     // 0x0f8
    uint8 unknown_0f9[0x7];
    float soundHal;                                             // 0x100
    float VoiceHal;                                             // 0x104
    float Scotomas;                                             // 0x108
    float ColorTrans;                                           // 0x10c
    float SizeTrans;                                            // 0x110
    float Contours;                                             // 0x114
    float ImgCreation;                                          // 0x118
    float SelfHearthHear;                                       // 0x11c
    float TimeMultiplier;                                       // 0x120
    float FOVMultiplier;                                        // 0x124
    float THC;                                                  // 0x128
    float THCSativa;                                            // 0x12c
    float Amfetamina;                                           // 0x130
    float Metaamfetamina;                                       // 0x134
    float MDMA;                                                 // 0x138
    float Ergolina;                                             // 0x13c
    float Tryptamina;                                           // 0x140
    float Psylocybina;                                          // 0x144
    float Alkaloid;                                             // 0x148
    float Diamorfina;                                           // 0x14c
    float Piperydyna;                                           // 0x150
    uint8 unknown_154[0x4];

#include "methods/UEB_Perception.h"
};

static_assert(offsetof(UEB_Perception, innerType) == 0xf0, "layout");
static_assert(offsetof(UEB_Perception, saveInnerPropertiesCount) == 0xf4, "layout");
static_assert(offsetof(UEB_Perception, blockCancelEffect) == 0xf8, "layout");
static_assert(offsetof(UEB_Perception, soundHal) == 0x100, "layout");
static_assert(offsetof(UEB_Perception, VoiceHal) == 0x104, "layout");
static_assert(offsetof(UEB_Perception, Scotomas) == 0x108, "layout");
static_assert(offsetof(UEB_Perception, ColorTrans) == 0x10c, "layout");
static_assert(offsetof(UEB_Perception, SizeTrans) == 0x110, "layout");
static_assert(offsetof(UEB_Perception, Contours) == 0x114, "layout");
static_assert(offsetof(UEB_Perception, ImgCreation) == 0x118, "layout");
static_assert(offsetof(UEB_Perception, SelfHearthHear) == 0x11c, "layout");
static_assert(offsetof(UEB_Perception, TimeMultiplier) == 0x120, "layout");
static_assert(offsetof(UEB_Perception, FOVMultiplier) == 0x124, "layout");
static_assert(offsetof(UEB_Perception, THC) == 0x128, "layout");
static_assert(offsetof(UEB_Perception, THCSativa) == 0x12c, "layout");
static_assert(offsetof(UEB_Perception, Amfetamina) == 0x130, "layout");
static_assert(offsetof(UEB_Perception, Metaamfetamina) == 0x134, "layout");
static_assert(offsetof(UEB_Perception, MDMA) == 0x138, "layout");
static_assert(offsetof(UEB_Perception, Ergolina) == 0x13c, "layout");
static_assert(offsetof(UEB_Perception, Tryptamina) == 0x140, "layout");
static_assert(offsetof(UEB_Perception, Psylocybina) == 0x144, "layout");
static_assert(offsetof(UEB_Perception, Alkaloid) == 0x148, "layout");
static_assert(offsetof(UEB_Perception, Diamorfina) == 0x14c, "layout");
static_assert(offsetof(UEB_Perception, Piperydyna) == 0x150, "layout");
static_assert(sizeof(UEB_Perception) == 0x158, "layout");
