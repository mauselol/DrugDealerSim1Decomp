#pragma once
// src: reflection C:\dds-root\dds-decomp\inventory\reflection.jsonl
// Class: BP_CharacterBaseWithHealth_C  (source: BP_CharacterBaseWithHealth.json; super index: -18; reflection properties: 6)
// Functions (reflection): ExecuteUbergraph_BP_CharacterBaseWithHealth, ReceiveBeginPlay, Damage, UserConstructionScript

#include <cstdint>

struct FStructName;  // placeholder: struct name not in reflection record

struct BP_CharacterBaseWithHealth_C_Props {
    FStructName UberGraphFrame;  // Struct name not in reflection record; flags: CPF_Transient, CPF_DuplicateTransient
    bool AmI_Alive;  // flags: CPF_Edit, CPF_BlueprintVisible; reflection name: 'AmI Alive?'
    float Health;  // flags: CPF_Edit, CPF_BlueprintVisible
    int32_t EntryPoint;  // flags: CPF_BlueprintVisible, CPF_BlueprintReadOnly, CPF_Parm
    float Damage;  // flags: CPF_BlueprintVisible, CPF_BlueprintReadOnly, CPF_Parm
    float K2Node_Event_Damage;  // flags: CPF_None
};
