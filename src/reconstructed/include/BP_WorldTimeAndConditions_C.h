#pragma once
// src: reflection C:\dds-root\dds-decomp\inventory\reflection.jsonl
// Class: BP_WorldTimeAndConditions_C  (source: BP_WorldTimeAndConditions.json; super index: -22; reflection properties: 11)
// Functions (reflection): ExecuteUbergraph_BP_WorldTimeAndConditions, InWorldInitiated, updateShadowStatus, ShadowsSettingsChanged, ReceiveBeginPlay, UserConstructionScript

#include <cstdint>

class UObject;
struct FStructName;  // placeholder: struct name not in reflection record
template <typename T> class TArray;

struct BP_WorldTimeAndConditions_C_Props {
    FStructName UberGraphFrame;  // Struct name not in reflection record; flags: CPF_Transient, CPF_DuplicateTransient
    UObject* RamaSave;  // flags: CPF_BlueprintVisible, CPF_InstancedReference, CPF_NonTransactional
    int32_t EntryPoint;  // flags: CPF_BlueprintVisible, CPF_BlueprintReadOnly, CPF_Parm
    TArray<UObject*> CallFunc_GetAllActorsOfClass_OutActors;  // flags: CPF_ReferenceParm
    TArray<UObject*> CallFunc_GetAllActorsOfClass_OutActors1;  // flags: CPF_ReferenceParm
    bool CallFunc_GetCurrentShadowSettings_moonShadows;  // flags: CPF_None
    bool CallFunc_GetCurrentShadowSettings_sunShadows;  // flags: CPF_None
    bool CallFunc_IsValid_ReturnValue;  // flags: CPF_None
    bool worldInitiated;  // flags: CPF_Edit, CPF_BlueprintVisible, CPF_DisableEditOnInstance
    UObject* CallFunc_Array_Get_Item;  // flags: CPF_None
    UObject* CallFunc_Array_Get_Item1;  // flags: CPF_None
};
