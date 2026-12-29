#pragma once
// Known fields of ATriggeredDrugEffect (Unreal parent: AActor). To name more, split an unknown_ block.
#include "core.h"
#include "types/FTriggeredEffectSet.h"

class ATriggeredDrugEffect {
public:
    uint8 unknown_000[0x328];
    bool hasTriggered;                                          // 0x328
    bool ListAssociated;                                        // 0x329
    uint8 unknown_32a[0x2];
    int32 substanceIndex;                                       // 0x32c
    float wutDeb;                                               // 0x330
    bool TakeTriggered;                                         // 0x334
    bool AddictionTriggered;                                    // 0x335
    bool ToleranceTriggered;                                    // 0x336
    uint8 unknown_337[0x1];
    int32 substanceIndexTriggering;                             // 0x338
    bool liveEffect;                                            // 0x33c
    uint8 unknown_33d[0x3];
    float TimeToLive;                                           // 0x340
    bool continousEffect;                                       // 0x344
    uint8 unknown_345[0x3];
    float cooldownTime;                                         // 0x348
    bool isNPCEffect;                                           // 0x34c
    uint8 unknown_34d[0x3];
    int32 bp_InnerIndex;                                        // 0x350
    uint8 unknown_354[0x4];
    FTriggeredEffectSet StartBlockList;                         // 0x358
    int32 StartCount;                                           // 0x3a8
    float LastTriggeredTime;                                    // 0x3ac
    float LastTriggeredEndTime;                                 // 0x3b0
    bool isWorking;                                             // 0x3b4
    uint8 unknown_3b5[0x3];
    class ASubstancesAndEffects* rootHandler;                   // 0x3b8
    uint8 unknown_3c0[0x28];
    bool ETA_IsTriggering;                                      // 0x3e8
    bool ETA_CanTriggerAlone;                                   // 0x3e9
    bool ETA_CheckAsEqualAndLess;                               // 0x3ea
    uint8 unknown_3eb[0x1];
    float ETA_ActivateValue;                                    // 0x3ec
    bool ETT_IsTriggering;                                      // 0x3f0
    bool ETT_CanTriggerAlone;                                   // 0x3f1
    bool ETT_CheckAsEqualAndLess;                               // 0x3f2
    uint8 unknown_3f3[0x1];
    float ETT_ActivateValue;                                    // 0x3f4
    bool HB_IsTriggering;                                       // 0x3f8
    bool HB_CanTriggerAlone;                                    // 0x3f9
    bool HB_ActivateWhenAll;                                    // 0x3fa
    bool HB_CheckAsEqualAndLess;                                // 0x3fb
    bool HBC_nervousSystem;                                     // 0x3fc
    bool HBC_digestiveSystem;                                   // 0x3fd
    bool HBC_urinaryTract;                                      // 0x3fe
    bool HBC_liver;                                             // 0x3ff
    bool HBC_kidneys;                                           // 0x400
    bool HBC_circulatory;                                       // 0x401
    bool HBC_respiratory;                                       // 0x402
    bool HBC_heart;                                             // 0x403
    uint8 unknown_404[0x4];
    class UEB_BodyHealth* BodyHealthTriggerValues;              // 0x408
    bool Spirit_IsTriggering;                                   // 0x410
    bool Spirit_CanTriggerAlone;                                // 0x411
    bool Spirit_ActivateWhenAll;                                // 0x412
    bool Spirit_CheckAsEqualAndLess;                            // 0x413
    bool SC_Afraid;                                             // 0x414
    bool SC_Agrresive;                                          // 0x415
    bool SC_Sad;                                                // 0x416
    bool SC_Happy;                                              // 0x417
    bool SC_Calm;                                               // 0x418
    bool SC_Enraged;                                            // 0x419
    uint8 unknown_41a[0x6];
    class UEB_Spirit* SpiritTriggerValues;                      // 0x420
    bool Per_IsTriggering;                                      // 0x428
    bool Per_CanTriggerAlone;                                   // 0x429
    bool Per_ActivateWhenAll;                                   // 0x42a
    bool Per_CheckAsEqualAndLess;                               // 0x42b
    bool PRC_SoundHal;                                          // 0x42c
    bool PRC_VoiceHal;                                          // 0x42d
    bool PRC_Scotomas;                                          // 0x42e
    bool PRC_ColorTrans;                                        // 0x42f
    bool PRC_SizeTrans;                                         // 0x430
    bool PRC_Contours;                                          // 0x431
    bool PRC_ImgCreation;                                       // 0x432
    bool PRC_SelfHearthHear;                                    // 0x433
    bool PRC_TimeMultiplier;                                    // 0x434
    bool PRC_FOVMultiplier;                                     // 0x435
    bool PRC_THC;                                               // 0x436
    bool PRC_THCSativa;                                         // 0x437
    bool PRC_Amfetamina;                                        // 0x438
    bool PRC_Metaamfetamina;                                    // 0x439
    bool PRC_MDMA;                                              // 0x43a
    bool PRC_Ergolina;                                          // 0x43b
    bool PRC_Tryptamina;                                        // 0x43c
    bool PRC_Psylocybina;                                       // 0x43d
    bool PRC_Alkaloid;                                          // 0x43e
    bool PRC_Diamorfina;                                        // 0x43f
    bool PRC_Piperydyna;                                        // 0x440
    uint8 unknown_441[0x7];
    class UEB_Perception* PerceptionTriggerValues;              // 0x448
    bool BFuncs_IsTriggering;                                   // 0x450
    bool BFuncs_CanTriggerAlone;                                // 0x451
    bool BFuncs_ActivateWhenAll;                                // 0x452
    bool BFuncs_CheckAsEqualAndLess;                            // 0x453
    bool BFC_Mathematics;                                       // 0x454
    bool BFC_Navigation;                                        // 0x455
    bool BFC_Observation;                                       // 0x456
    bool BFC_Communication;                                     // 0x457
    class UEB_BrainFunctions* BrainFuncsTriggerValues;          // 0x458
    bool Phys_IsTriggering;                                     // 0x460
    bool Phys_CanTriggerAlone;                                  // 0x461
    bool Phys_ActivateWhenAll;                                  // 0x462
    bool Phys_CheckAsEqualAndLess;                              // 0x463
    bool PHC_MovementSpeed;                                     // 0x464
    bool PHC_StaminaMultiplier;                                 // 0x465
    bool PHC_MovementCoordination;                              // 0x466
    bool PHC_IrisDisfunction;                                   // 0x467
    bool PHC_Seizures;                                          // 0x468
    uint8 unknown_469[0x7];
    class UEB_Physical* PhysicalTriggerValues;                  // 0x470
    float tickTime;                                             // 0x478
    int32 framesPassed;                                         // 0x47c
    int32 nonCalcFramesCount;                                   // 0x480
    int32 framesOffset;                                         // 0x484
    int32 minCalcFramesSkip;                                    // 0x488
    float minTimeSkip;                                          // 0x48c
    float EffectStartInnerTime;                                 // 0x490
    float EffectEndInnerTime;                                   // 0x494
    float InnerEffectTimer;                                     // 0x498
    float EffectStartRootTime;                                  // 0x49c
    float EffectEndRootTime;                                    // 0x4a0
    bool DrugSessionRun;                                        // 0x4a4
    uint8 unknown_4a5[0x3];
    class AHumanoidActor* HealthObject;                         // 0x4a8

#include "methods/ATriggeredDrugEffect.h"
};

static_assert(offsetof(ATriggeredDrugEffect, hasTriggered) == 0x328, "layout");
static_assert(offsetof(ATriggeredDrugEffect, ListAssociated) == 0x329, "layout");
static_assert(offsetof(ATriggeredDrugEffect, substanceIndex) == 0x32c, "layout");
static_assert(offsetof(ATriggeredDrugEffect, wutDeb) == 0x330, "layout");
static_assert(offsetof(ATriggeredDrugEffect, TakeTriggered) == 0x334, "layout");
static_assert(offsetof(ATriggeredDrugEffect, AddictionTriggered) == 0x335, "layout");
static_assert(offsetof(ATriggeredDrugEffect, ToleranceTriggered) == 0x336, "layout");
static_assert(offsetof(ATriggeredDrugEffect, substanceIndexTriggering) == 0x338, "layout");
static_assert(offsetof(ATriggeredDrugEffect, liveEffect) == 0x33c, "layout");
static_assert(offsetof(ATriggeredDrugEffect, TimeToLive) == 0x340, "layout");
static_assert(offsetof(ATriggeredDrugEffect, continousEffect) == 0x344, "layout");
static_assert(offsetof(ATriggeredDrugEffect, cooldownTime) == 0x348, "layout");
static_assert(offsetof(ATriggeredDrugEffect, isNPCEffect) == 0x34c, "layout");
static_assert(offsetof(ATriggeredDrugEffect, bp_InnerIndex) == 0x350, "layout");
static_assert(offsetof(ATriggeredDrugEffect, StartBlockList) == 0x358, "layout");
static_assert(offsetof(ATriggeredDrugEffect, StartCount) == 0x3a8, "layout");
static_assert(offsetof(ATriggeredDrugEffect, LastTriggeredTime) == 0x3ac, "layout");
static_assert(offsetof(ATriggeredDrugEffect, LastTriggeredEndTime) == 0x3b0, "layout");
static_assert(offsetof(ATriggeredDrugEffect, isWorking) == 0x3b4, "layout");
static_assert(offsetof(ATriggeredDrugEffect, rootHandler) == 0x3b8, "layout");
static_assert(offsetof(ATriggeredDrugEffect, ETA_IsTriggering) == 0x3e8, "layout");
static_assert(offsetof(ATriggeredDrugEffect, ETA_CanTriggerAlone) == 0x3e9, "layout");
static_assert(offsetof(ATriggeredDrugEffect, ETA_CheckAsEqualAndLess) == 0x3ea, "layout");
static_assert(offsetof(ATriggeredDrugEffect, ETA_ActivateValue) == 0x3ec, "layout");
static_assert(offsetof(ATriggeredDrugEffect, ETT_IsTriggering) == 0x3f0, "layout");
static_assert(offsetof(ATriggeredDrugEffect, ETT_CanTriggerAlone) == 0x3f1, "layout");
static_assert(offsetof(ATriggeredDrugEffect, ETT_CheckAsEqualAndLess) == 0x3f2, "layout");
static_assert(offsetof(ATriggeredDrugEffect, ETT_ActivateValue) == 0x3f4, "layout");
static_assert(offsetof(ATriggeredDrugEffect, HB_IsTriggering) == 0x3f8, "layout");
static_assert(offsetof(ATriggeredDrugEffect, HB_CanTriggerAlone) == 0x3f9, "layout");
static_assert(offsetof(ATriggeredDrugEffect, HB_ActivateWhenAll) == 0x3fa, "layout");
static_assert(offsetof(ATriggeredDrugEffect, HB_CheckAsEqualAndLess) == 0x3fb, "layout");
static_assert(offsetof(ATriggeredDrugEffect, HBC_nervousSystem) == 0x3fc, "layout");
static_assert(offsetof(ATriggeredDrugEffect, HBC_digestiveSystem) == 0x3fd, "layout");
static_assert(offsetof(ATriggeredDrugEffect, HBC_urinaryTract) == 0x3fe, "layout");
static_assert(offsetof(ATriggeredDrugEffect, HBC_liver) == 0x3ff, "layout");
static_assert(offsetof(ATriggeredDrugEffect, HBC_kidneys) == 0x400, "layout");
static_assert(offsetof(ATriggeredDrugEffect, HBC_circulatory) == 0x401, "layout");
static_assert(offsetof(ATriggeredDrugEffect, HBC_respiratory) == 0x402, "layout");
static_assert(offsetof(ATriggeredDrugEffect, HBC_heart) == 0x403, "layout");
static_assert(offsetof(ATriggeredDrugEffect, BodyHealthTriggerValues) == 0x408, "layout");
static_assert(offsetof(ATriggeredDrugEffect, Spirit_IsTriggering) == 0x410, "layout");
static_assert(offsetof(ATriggeredDrugEffect, Spirit_CanTriggerAlone) == 0x411, "layout");
static_assert(offsetof(ATriggeredDrugEffect, Spirit_ActivateWhenAll) == 0x412, "layout");
static_assert(offsetof(ATriggeredDrugEffect, Spirit_CheckAsEqualAndLess) == 0x413, "layout");
static_assert(offsetof(ATriggeredDrugEffect, SC_Afraid) == 0x414, "layout");
static_assert(offsetof(ATriggeredDrugEffect, SC_Agrresive) == 0x415, "layout");
static_assert(offsetof(ATriggeredDrugEffect, SC_Sad) == 0x416, "layout");
static_assert(offsetof(ATriggeredDrugEffect, SC_Happy) == 0x417, "layout");
static_assert(offsetof(ATriggeredDrugEffect, SC_Calm) == 0x418, "layout");
static_assert(offsetof(ATriggeredDrugEffect, SC_Enraged) == 0x419, "layout");
static_assert(offsetof(ATriggeredDrugEffect, SpiritTriggerValues) == 0x420, "layout");
static_assert(offsetof(ATriggeredDrugEffect, Per_IsTriggering) == 0x428, "layout");
static_assert(offsetof(ATriggeredDrugEffect, Per_CanTriggerAlone) == 0x429, "layout");
static_assert(offsetof(ATriggeredDrugEffect, Per_ActivateWhenAll) == 0x42a, "layout");
static_assert(offsetof(ATriggeredDrugEffect, Per_CheckAsEqualAndLess) == 0x42b, "layout");
static_assert(offsetof(ATriggeredDrugEffect, PRC_SoundHal) == 0x42c, "layout");
static_assert(offsetof(ATriggeredDrugEffect, PRC_VoiceHal) == 0x42d, "layout");
static_assert(offsetof(ATriggeredDrugEffect, PRC_Scotomas) == 0x42e, "layout");
static_assert(offsetof(ATriggeredDrugEffect, PRC_ColorTrans) == 0x42f, "layout");
static_assert(offsetof(ATriggeredDrugEffect, PRC_SizeTrans) == 0x430, "layout");
static_assert(offsetof(ATriggeredDrugEffect, PRC_Contours) == 0x431, "layout");
static_assert(offsetof(ATriggeredDrugEffect, PRC_ImgCreation) == 0x432, "layout");
static_assert(offsetof(ATriggeredDrugEffect, PRC_SelfHearthHear) == 0x433, "layout");
static_assert(offsetof(ATriggeredDrugEffect, PRC_TimeMultiplier) == 0x434, "layout");
static_assert(offsetof(ATriggeredDrugEffect, PRC_FOVMultiplier) == 0x435, "layout");
static_assert(offsetof(ATriggeredDrugEffect, PRC_THC) == 0x436, "layout");
static_assert(offsetof(ATriggeredDrugEffect, PRC_THCSativa) == 0x437, "layout");
static_assert(offsetof(ATriggeredDrugEffect, PRC_Amfetamina) == 0x438, "layout");
static_assert(offsetof(ATriggeredDrugEffect, PRC_Metaamfetamina) == 0x439, "layout");
static_assert(offsetof(ATriggeredDrugEffect, PRC_MDMA) == 0x43a, "layout");
static_assert(offsetof(ATriggeredDrugEffect, PRC_Ergolina) == 0x43b, "layout");
static_assert(offsetof(ATriggeredDrugEffect, PRC_Tryptamina) == 0x43c, "layout");
static_assert(offsetof(ATriggeredDrugEffect, PRC_Psylocybina) == 0x43d, "layout");
static_assert(offsetof(ATriggeredDrugEffect, PRC_Alkaloid) == 0x43e, "layout");
static_assert(offsetof(ATriggeredDrugEffect, PRC_Diamorfina) == 0x43f, "layout");
static_assert(offsetof(ATriggeredDrugEffect, PRC_Piperydyna) == 0x440, "layout");
static_assert(offsetof(ATriggeredDrugEffect, PerceptionTriggerValues) == 0x448, "layout");
static_assert(offsetof(ATriggeredDrugEffect, BFuncs_IsTriggering) == 0x450, "layout");
static_assert(offsetof(ATriggeredDrugEffect, BFuncs_CanTriggerAlone) == 0x451, "layout");
static_assert(offsetof(ATriggeredDrugEffect, BFuncs_ActivateWhenAll) == 0x452, "layout");
static_assert(offsetof(ATriggeredDrugEffect, BFuncs_CheckAsEqualAndLess) == 0x453, "layout");
static_assert(offsetof(ATriggeredDrugEffect, BFC_Mathematics) == 0x454, "layout");
static_assert(offsetof(ATriggeredDrugEffect, BFC_Navigation) == 0x455, "layout");
static_assert(offsetof(ATriggeredDrugEffect, BFC_Observation) == 0x456, "layout");
static_assert(offsetof(ATriggeredDrugEffect, BFC_Communication) == 0x457, "layout");
static_assert(offsetof(ATriggeredDrugEffect, BrainFuncsTriggerValues) == 0x458, "layout");
static_assert(offsetof(ATriggeredDrugEffect, Phys_IsTriggering) == 0x460, "layout");
static_assert(offsetof(ATriggeredDrugEffect, Phys_CanTriggerAlone) == 0x461, "layout");
static_assert(offsetof(ATriggeredDrugEffect, Phys_ActivateWhenAll) == 0x462, "layout");
static_assert(offsetof(ATriggeredDrugEffect, Phys_CheckAsEqualAndLess) == 0x463, "layout");
static_assert(offsetof(ATriggeredDrugEffect, PHC_MovementSpeed) == 0x464, "layout");
static_assert(offsetof(ATriggeredDrugEffect, PHC_StaminaMultiplier) == 0x465, "layout");
static_assert(offsetof(ATriggeredDrugEffect, PHC_MovementCoordination) == 0x466, "layout");
static_assert(offsetof(ATriggeredDrugEffect, PHC_IrisDisfunction) == 0x467, "layout");
static_assert(offsetof(ATriggeredDrugEffect, PHC_Seizures) == 0x468, "layout");
static_assert(offsetof(ATriggeredDrugEffect, PhysicalTriggerValues) == 0x470, "layout");
static_assert(offsetof(ATriggeredDrugEffect, tickTime) == 0x478, "layout");
static_assert(offsetof(ATriggeredDrugEffect, framesPassed) == 0x47c, "layout");
static_assert(offsetof(ATriggeredDrugEffect, nonCalcFramesCount) == 0x480, "layout");
static_assert(offsetof(ATriggeredDrugEffect, framesOffset) == 0x484, "layout");
static_assert(offsetof(ATriggeredDrugEffect, minCalcFramesSkip) == 0x488, "layout");
static_assert(offsetof(ATriggeredDrugEffect, minTimeSkip) == 0x48c, "layout");
static_assert(offsetof(ATriggeredDrugEffect, EffectStartInnerTime) == 0x490, "layout");
static_assert(offsetof(ATriggeredDrugEffect, EffectEndInnerTime) == 0x494, "layout");
static_assert(offsetof(ATriggeredDrugEffect, InnerEffectTimer) == 0x498, "layout");
static_assert(offsetof(ATriggeredDrugEffect, EffectStartRootTime) == 0x49c, "layout");
static_assert(offsetof(ATriggeredDrugEffect, EffectEndRootTime) == 0x4a0, "layout");
static_assert(offsetof(ATriggeredDrugEffect, DrugSessionRun) == 0x4a4, "layout");
static_assert(offsetof(ATriggeredDrugEffect, HealthObject) == 0x4a8, "layout");
static_assert(sizeof(ATriggeredDrugEffect) == 0x4b0, "layout");
