#pragma once
// src: reflection C:\dds-root\dds-decomp\inventory\reflection.jsonl
// Class: BP_Tunnel_Lamp_C  (source: BP_Tunnel_Lamp.json; super index: -14; reflection properties: 23)
// Functions (reflection): ExecuteUbergraph_BP_Tunnel_Lamp, ReceiveBeginPlay, blinkingAnim__UpdateFunc, blinkingAnim__FinishedFunc, UserConstructionScript

#include <cstdint>

class UObject;
struct FStructName;  // placeholder: struct name not in reflection record

struct BP_Tunnel_Lamp_C_Props {
    FStructName UberGraphFrame;  // Struct name not in reflection record; flags: CPF_Transient, CPF_DuplicateTransient
    bool blinking;  // flags: CPF_Edit, CPF_BlueprintVisible
    bool damaged;  // flags: CPF_Edit, CPF_BlueprintVisible
    bool dead;  // flags: CPF_Edit, CPF_BlueprintVisible
    uint8_t blinkingAnim__Direction_92E1123A4F2C9C292D8028AF6646CB45;  // flags: CPF_None
    float baseIntensity;  // flags: CPF_Edit, CPF_BlueprintVisible, CPF_DisableEditOnInstance
    float baseIntensity2;  // flags: CPF_Edit, CPF_BlueprintVisible, CPF_DisableEditOnInstance
    float blinkingAnim_NewTrack_0_92E1123A4F2C9C292D8028AF6646CB45;  // flags: CPF_None
    UObject* BlinkingBuzz;  // flags: CPF_BlueprintVisible, CPF_InstancedReference, CPF_NonTransactional
    int32_t EntryPoint;  // flags: CPF_BlueprintVisible, CPF_BlueprintReadOnly, CPF_Parm
    float CallFunc_Multiply_FloatFloat_ReturnValue;  // flags: CPF_None
    float CallFunc_Multiply_FloatFloat_ReturnValue1;  // flags: CPF_None
    float CallFunc_RandomFloatInRange_ReturnValue;  // flags: CPF_None
    float CallFunc_Subtract_FloatFloat_ReturnValue;  // flags: CPF_None
    float rangeModifier;  // flags: CPF_Edit, CPF_BlueprintVisible
    UObject* LightMesh_Mesh;  // flags: CPF_BlueprintVisible, CPF_InstancedReference, CPF_NonTransactional
    UObject* SpotLight;  // flags: CPF_BlueprintVisible, CPF_InstancedReference, CPF_NonTransactional
    UObject* PointLight2;  // flags: CPF_BlueprintVisible, CPF_InstancedReference, CPF_NonTransactional
    UObject* CallFunc_CreateDynamicMaterialInstance_ReturnValue;  // flags: CPF_None
    UObject* CallFunc_GetMaterial_ReturnValue;  // flags: CPF_None
    UObject* Audio;  // flags: CPF_BlueprintVisible, CPF_InstancedReference, CPF_NonTransactional
    UObject* blinkingAnim;  // flags: CPF_BlueprintVisible, CPF_InstancedReference
    UObject* DefaultSceneRoot;  // flags: CPF_BlueprintVisible, CPF_InstancedReference, CPF_NonTransactional
};
