#pragma once
// src: reflection C:\dds-root\dds-decomp\inventory\reflection.jsonl
// Class: BP_decoScandiFloorLamp_C  (source: BP_decoScandiFloorLamp.json; super index: -1; reflection properties: 5)
// Functions (reflection): ExecuteUbergraph_BP_decoScandiFloorLamp, InputToggleOn, InputToggleOff, ReceiveBeginPlay, UserConstructionScript

#include <cstdint>

class UObject;
struct FStructName;  // placeholder: struct name not in reflection record

struct BP_decoScandiFloorLamp_C_Props {
    FStructName UberGraphFrame;  // Struct name not in reflection record; flags: CPF_Transient, CPF_DuplicateTransient
    UObject* PointLight;  // flags: CPF_BlueprintVisible, CPF_InstancedReference, CPF_NonTransactional
    UObject* LightSwitch;  // flags: CPF_Edit, CPF_BlueprintVisible, CPF_DisableEditOnInstance
    UObject* CallFunc_CreateDynamicMaterialInstance_ReturnValue;  // flags: CPF_None
    int32_t EntryPoint;  // flags: CPF_BlueprintVisible, CPF_BlueprintReadOnly, CPF_Parm
};
