#pragma once
// src: reflection C:\dds-root\dds-decomp\inventory\reflection.jsonl
// Class: BP_TDE_Tryptamina_C  (source: BP_TDE_Tryptamina.json; super index: -17; reflection properties: 11)
// Functions (reflection): ExecuteUbergraph_BP_TDE_Tryptamina, EndEffect, EffectTick, StartEffect, UserConstructionScript

#include <cstdint>

class UObject;
struct FStructName;  // placeholder: struct name not in reflection record

struct BP_TDE_Tryptamina_C_Props {
    FStructName UberGraphFrame;  // Struct name not in reflection record; flags: CPF_Transient, CPF_DuplicateTransient
    UObject* DMT;  // flags: CPF_BlueprintVisible, CPF_InstancedReference, CPF_NonTransactional
    int32_t EntryPoint;  // flags: CPF_BlueprintVisible, CPF_BlueprintReadOnly, CPF_Parm
    bool CallFunc_Greater_FloatFloat_ReturnValue;  // flags: CPF_None
    bool CallFunc_IsPlaying_ReturnValue;  // flags: CPF_None
    float DeltaTime;  // flags: CPF_BlueprintVisible, CPF_BlueprintReadOnly, CPF_Parm
    float CallFunc_GetCurrentConcentration_ReturnValue;  // flags: CPF_None
    float CallFunc_MapRangeClamped_ReturnValue;  // flags: CPF_None
    float K2Node_Event_DeltaTime;  // flags: CPF_None
    float maxVol;  // flags: CPF_Edit, CPF_BlueprintVisible, CPF_DisableEditOnInstance
    UObject* DefaultSceneRoot;  // flags: CPF_BlueprintVisible, CPF_InstancedReference, CPF_NonTransactional
};
