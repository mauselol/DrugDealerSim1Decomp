#pragma once
// Known fields of ASubstancesAndEffects (Unreal parent: AActor). To name more, split an unknown_ block.
#include "core.h"

class ASubstancesAndEffects {
public:
    uint8 unknown_000[0x34];
    uint8 tickFlags;                                            // 0x034, PrimaryActorTick of AActor
    uint8 unknown_035[0x2f3];
    TSubclassOf<class AHumanoidActor> BPT_HealthObject;         // 0x328
    class AHumanoidActor* HealthObject;                         // 0x330
    uint8 StdEffectsList_raw[0x50];  // TSet<ATriggeredDrugEffect*>, 0x338
    bool AutoSubstancesSearch;                                  // 0x388
    uint8 unknown_389[0x7];
    uint8 ActiveEffects_raw[0x50];  // TSet<ATriggeredDrugEffect*>, 0x390
    bool AutoTriggeredEffectsSearch;                            // 0x3e0
    uint8 unknown_3e1[0x7];
    TSubclassOf<class AActiveSubstance> BPT_THC;                // 0x3e8
    class AActiveSubstance* BD_THC;                             // 0x3f0
    uint8 TDES_THC_raw[0x50];  // TSet<ATriggeredDrugEffect*>, 0x3f8
    TSubclassOf<class AActiveSubstance> BPT_THCSativa;          // 0x448
    class AActiveSubstance* BD_THCSativa;                       // 0x450
    uint8 TDES_THCSativa_raw[0x50];  // TSet<ATriggeredDrugEffect*>, 0x458
    TSubclassOf<class AActiveSubstance> BPT_Amfetamina;         // 0x4a8
    class AActiveSubstance* BD_Amfetamina;                      // 0x4b0
    uint8 TDES_Amfetamina_raw[0x50];  // TSet<ATriggeredDrugEffect*>, 0x4b8
    TSubclassOf<class AActiveSubstance> BPT_Metaamfetamina;     // 0x508
    class AActiveSubstance* BD_Metaamfetamina;                  // 0x510
    uint8 TDES_Metaamfetamina_raw[0x50];  // TSet<ATriggeredDrugEffect*>, 0x518
    TSubclassOf<class AActiveSubstance> BPT_MDMA;               // 0x568
    class AActiveSubstance* BD_MDMA;                            // 0x570
    uint8 TDES_MDMA_raw[0x50];  // TSet<ATriggeredDrugEffect*>, 0x578
    TSubclassOf<class AActiveSubstance> BPT_Ergolina;           // 0x5c8
    class AActiveSubstance* BD_Ergolina;                        // 0x5d0
    uint8 TDES_Ergolina_raw[0x50];  // TSet<ATriggeredDrugEffect*>, 0x5d8
    TSubclassOf<class AActiveSubstance> BPT_Tryptamina;         // 0x628
    class AActiveSubstance* BD_Tryptamina;                      // 0x630
    uint8 TDES_Tryptamina_raw[0x50];  // TSet<ATriggeredDrugEffect*>, 0x638
    TSubclassOf<class AActiveSubstance> BPT_Psylocybina;        // 0x688
    class AActiveSubstance* BD_Psylocybina;                     // 0x690
    uint8 TDES_Psylocybina_raw[0x50];  // TSet<ATriggeredDrugEffect*>, 0x698
    TSubclassOf<class AActiveSubstance> BPT_Alkaloid;           // 0x6e8
    class AActiveSubstance* BD_Alkaloid;                        // 0x6f0
    uint8 TDES_Alkaloid_raw[0x50];  // TSet<ATriggeredDrugEffect*>, 0x6f8
    TSubclassOf<class AActiveSubstance> BPT_Diamorfina;         // 0x748
    class AActiveSubstance* BD_Diamorfina;                      // 0x750
    uint8 TDES_Diamorfina_raw[0x50];  // TSet<ATriggeredDrugEffect*>, 0x758
    TSubclassOf<class AActiveSubstance> BPT_Piperydyna;         // 0x7a8
    class AActiveSubstance* BD_Piperydyna;                      // 0x7b0
    uint8 TDES_Piperydyna_raw[0x50];  // TSet<ATriggeredDrugEffect*>, 0x7b8
    class USDB_BodyHealthComp* FactorDefaults;                  // 0x808
    class USDB_BodyHealthComp* MinValues;                       // 0x810
    class USDB_BodyHealthComp* MaxValues;                       // 0x818
    int32 MajorVersion;                                         // 0x820
    int32 SubVersion;                                           // 0x824
    int32 MaxSubstances;                                        // 0x828
    float selfTimer;                                            // 0x82c
    bool tempSubsBeingAbs;                                      // 0x830
    uint8 unknown_831[0x7];

#include "methods/ASubstancesAndEffects.h"
};

static_assert(offsetof(ASubstancesAndEffects, tickFlags) == 0x34, "layout");
static_assert(offsetof(ASubstancesAndEffects, BPT_HealthObject) == 0x328, "layout");
static_assert(offsetof(ASubstancesAndEffects, HealthObject) == 0x330, "layout");
static_assert(offsetof(ASubstancesAndEffects, StdEffectsList_raw) == 0x338, "layout");
static_assert(offsetof(ASubstancesAndEffects, AutoSubstancesSearch) == 0x388, "layout");
static_assert(offsetof(ASubstancesAndEffects, ActiveEffects_raw) == 0x390, "layout");
static_assert(offsetof(ASubstancesAndEffects, AutoTriggeredEffectsSearch) == 0x3e0, "layout");
static_assert(offsetof(ASubstancesAndEffects, BPT_THC) == 0x3e8, "layout");
static_assert(offsetof(ASubstancesAndEffects, BD_THC) == 0x3f0, "layout");
static_assert(offsetof(ASubstancesAndEffects, TDES_THC_raw) == 0x3f8, "layout");
static_assert(offsetof(ASubstancesAndEffects, BPT_THCSativa) == 0x448, "layout");
static_assert(offsetof(ASubstancesAndEffects, BD_THCSativa) == 0x450, "layout");
static_assert(offsetof(ASubstancesAndEffects, TDES_THCSativa_raw) == 0x458, "layout");
static_assert(offsetof(ASubstancesAndEffects, BPT_Amfetamina) == 0x4a8, "layout");
static_assert(offsetof(ASubstancesAndEffects, BD_Amfetamina) == 0x4b0, "layout");
static_assert(offsetof(ASubstancesAndEffects, TDES_Amfetamina_raw) == 0x4b8, "layout");
static_assert(offsetof(ASubstancesAndEffects, BPT_Metaamfetamina) == 0x508, "layout");
static_assert(offsetof(ASubstancesAndEffects, BD_Metaamfetamina) == 0x510, "layout");
static_assert(offsetof(ASubstancesAndEffects, TDES_Metaamfetamina_raw) == 0x518, "layout");
static_assert(offsetof(ASubstancesAndEffects, BPT_MDMA) == 0x568, "layout");
static_assert(offsetof(ASubstancesAndEffects, BD_MDMA) == 0x570, "layout");
static_assert(offsetof(ASubstancesAndEffects, TDES_MDMA_raw) == 0x578, "layout");
static_assert(offsetof(ASubstancesAndEffects, BPT_Ergolina) == 0x5c8, "layout");
static_assert(offsetof(ASubstancesAndEffects, BD_Ergolina) == 0x5d0, "layout");
static_assert(offsetof(ASubstancesAndEffects, TDES_Ergolina_raw) == 0x5d8, "layout");
static_assert(offsetof(ASubstancesAndEffects, BPT_Tryptamina) == 0x628, "layout");
static_assert(offsetof(ASubstancesAndEffects, BD_Tryptamina) == 0x630, "layout");
static_assert(offsetof(ASubstancesAndEffects, TDES_Tryptamina_raw) == 0x638, "layout");
static_assert(offsetof(ASubstancesAndEffects, BPT_Psylocybina) == 0x688, "layout");
static_assert(offsetof(ASubstancesAndEffects, BD_Psylocybina) == 0x690, "layout");
static_assert(offsetof(ASubstancesAndEffects, TDES_Psylocybina_raw) == 0x698, "layout");
static_assert(offsetof(ASubstancesAndEffects, BPT_Alkaloid) == 0x6e8, "layout");
static_assert(offsetof(ASubstancesAndEffects, BD_Alkaloid) == 0x6f0, "layout");
static_assert(offsetof(ASubstancesAndEffects, TDES_Alkaloid_raw) == 0x6f8, "layout");
static_assert(offsetof(ASubstancesAndEffects, BPT_Diamorfina) == 0x748, "layout");
static_assert(offsetof(ASubstancesAndEffects, BD_Diamorfina) == 0x750, "layout");
static_assert(offsetof(ASubstancesAndEffects, TDES_Diamorfina_raw) == 0x758, "layout");
static_assert(offsetof(ASubstancesAndEffects, BPT_Piperydyna) == 0x7a8, "layout");
static_assert(offsetof(ASubstancesAndEffects, BD_Piperydyna) == 0x7b0, "layout");
static_assert(offsetof(ASubstancesAndEffects, TDES_Piperydyna_raw) == 0x7b8, "layout");
static_assert(offsetof(ASubstancesAndEffects, FactorDefaults) == 0x808, "layout");
static_assert(offsetof(ASubstancesAndEffects, MinValues) == 0x810, "layout");
static_assert(offsetof(ASubstancesAndEffects, MaxValues) == 0x818, "layout");
static_assert(offsetof(ASubstancesAndEffects, MajorVersion) == 0x820, "layout");
static_assert(offsetof(ASubstancesAndEffects, SubVersion) == 0x824, "layout");
static_assert(offsetof(ASubstancesAndEffects, MaxSubstances) == 0x828, "layout");
static_assert(offsetof(ASubstancesAndEffects, selfTimer) == 0x82c, "layout");
static_assert(offsetof(ASubstancesAndEffects, tempSubsBeingAbs) == 0x830, "layout");
static_assert(sizeof(ASubstancesAndEffects) == 0x838, "layout");
