#pragma once
// src: reflection C:\dds-root\dds-decomp\inventory\reflection.jsonl
// Class: BP_LightSource_C  (source: BP_LightSource.json; super index: -9; reflection properties: 7)
// Functions (reflection): UserConstructionScript

#include <cstdint>

class UObject;
struct FStructName;  // placeholder: struct name not in reflection record

struct BP_LightSource_C_Props {
    UObject* LightMesh;  // flags: CPF_BlueprintVisible, CPF_InstancedReference, CPF_NonTransactional
    UObject* CallFunc_CreateDynamicMaterialInstance_ReturnValue;  // flags: CPF_None
    float LightIntensity;  // flags: CPF_Edit, CPF_BlueprintVisible
    int32_t EmissionMaterialIndex;  // flags: CPF_Edit, CPF_BlueprintVisible, CPF_DisableEditOnInstance
    UObject* Light;  // flags: CPF_BlueprintVisible, CPF_InstancedReference, CPF_NonTransactional
    UObject* LightMaterial;  // flags: CPF_Edit, CPF_BlueprintVisible, CPF_DisableEditOnInstance
    FStructName LightColor;  // Struct name not in reflection record; flags: CPF_Edit, CPF_BlueprintVisible
};
