#pragma once
// src: reflection C:\dds-root\dds-decomp\inventory\reflection.jsonl
// Class: BP_TDE_THC_C  (source: BP_TDE_THC.json; super index: -14; reflection properties: 7)
// Functions (reflection): ExecuteUbergraph_BP_TDE_THC, StartEffect, EffectTick, EndEffect, UserConstructionScript

#include <cstdint>

class UObject;
struct FStructName;  // placeholder: struct name not in reflection record

struct BP_TDE_THC_C_Props {
    FStructName UberGraphFrame;  // Struct name not in reflection record; flags: CPF_Transient, CPF_DuplicateTransient
    UObject* DefaultSceneRoot;  // flags: CPF_BlueprintVisible, CPF_InstancedReference, CPF_NonTransactional
    int32_t EntryPoint;  // flags: CPF_BlueprintVisible, CPF_BlueprintReadOnly, CPF_Parm
    float DeltaTime;  // flags: CPF_BlueprintVisible, CPF_BlueprintReadOnly, CPF_Parm
    float K2Node_Event_DeltaTime;  // flags: CPF_None
    float rotSpeed;  // flags: CPF_Edit, CPF_BlueprintVisible, CPF_DisableEditOnInstance
    UObject* spawnedTree;  // flags: CPF_Edit, CPF_BlueprintVisible, CPF_DisableEditOnTemplate, CPF_DisableEditOnInstance
};
