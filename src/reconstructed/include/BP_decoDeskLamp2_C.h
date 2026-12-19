#pragma once
// src: reflection C:\dds-root\dds-decomp\inventory\reflection.jsonl
// Class: BP_decoDeskLamp2_C  (source: BP_decoDeskLamp2.json; super index: -1; reflection properties: 7)
// Functions (reflection): ExecuteUbergraph_BP_decoDeskLamp2, InputToggleOn, InputToggleOff, ReceiveBeginPlay, UserConstructionScript

#include <cstdint>

class UObject;
struct FStructName;  // placeholder: struct name not in reflection record

struct BP_decoDeskLamp2_C_Props {
    FStructName UberGraphFrame;  // Struct name not in reflection record; flags: CPF_Transient, CPF_DuplicateTransient
    UObject* PointLight;  // flags: CPF_BlueprintVisible, CPF_InstancedReference, CPF_NonTransactional
    UObject* DynLightMat;  // flags: CPF_Edit, CPF_BlueprintVisible, CPF_DisableEditOnInstance
    UObject* DynGlassMat;  // flags: CPF_Edit, CPF_BlueprintVisible, CPF_DisableEditOnInstance
    UObject* CallFunc_CreateDynamicMaterialInstance_ReturnValue1;  // flags: CPF_None
    UObject* CallFunc_CreateDynamicMaterialInstance_ReturnValue;  // flags: CPF_None
    int32_t EntryPoint;  // flags: CPF_BlueprintVisible, CPF_BlueprintReadOnly, CPF_Parm
};
