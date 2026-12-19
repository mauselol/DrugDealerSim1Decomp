#pragma once
// src: reflection C:\dds-root\dds-decomp\inventory\reflection.jsonl
// Class: BP_MyLockpickPuzzle_C  (source: BP_MyLockpickPuzzle.json; super index: -37; reflection properties: 41)
// Functions (reflection): ExecuteUbergraph_BP_MyLockpickPuzzle, EndTakingDamage, StartTakingDamage, animateBobbyPin, EndLockpick, Initiate, BrokenEvent, UnlockedDone, ReceiveTick, ReceiveBeginPlay, bobbyPinInit__UpdateFunc, bobbyPinInit__FinishedFunc, UserConstructionScript

#include <cstdint>

class UObject;
struct FStructName;  // placeholder: struct name not in reflection record

struct BP_MyLockpickPuzzle_C_Props {
    FStructName UberGraphFrame;  // Struct name not in reflection record; flags: CPF_Transient, CPF_DuplicateTransient
    UObject* breakLoop;  // flags: CPF_BlueprintVisible, CPF_InstancedReference, CPF_NonTransactional
    int32_t EntryPoint;  // flags: CPF_BlueprintVisible, CPF_BlueprintReadOnly, CPF_Parm
    bool CallFunc_checkBobbyPins_HasBobbyPins;  // flags: CPF_None
    bool K2Node_DynamicCast_bSuccess;  // flags: CPF_None
    bool K2Node_DynamicCast_bSuccess1;  // flags: CPF_None
    bool K2Node_DynamicCast_bSuccess2;  // flags: CPF_None
    bool K2Node_DynamicCast_bSuccess3;  // flags: CPF_None
    uint8_t bobbyPinInit__Direction_2ED72F4F4BEC4FBA276F308675FFEBB3;  // flags: CPF_None
    float bobbyPinInit_position_2ED72F4F4BEC4FBA276F308675FFEBB3;  // flags: CPF_None
    float bobbyPinLocOffset;  // flags: CPF_Edit, CPF_BlueprintVisible, CPF_DisableEditOnInstance
    float bobbyPinMoveRange;  // flags: CPF_Edit, CPF_BlueprintVisible, CPF_DisableEditOnInstance
    float CallFunc_Add_FloatFloat_ReturnValue;  // flags: CPF_None
    float CallFunc_Add_FloatFloat_ReturnValue1;  // flags: CPF_None
    float CallFunc_GetBobbyPinAngle_ReturnValue;  // flags: CPF_None
    float CallFunc_GetScrewDriverAngle_ReturnValue;  // flags: CPF_None
    float CallFunc_Multiply_FloatFloat_ReturnValue;  // flags: CPF_None
    float K2Node_Event_DeltaSeconds;  // flags: CPF_None
    float DeltaSeconds;  // flags: CPF_BlueprintVisible, CPF_BlueprintReadOnly, CPF_Parm
    int32_t CallFunc_checkBobbyPins_bobbyPinCount;  // flags: CPF_None
    UObject* bobbyPinInit;  // flags: CPF_BlueprintVisible, CPF_InstancedReference
    UObject* bobbyPinRotator;  // flags: CPF_BlueprintVisible, CPF_InstancedReference, CPF_NonTransactional
    UObject* DefaultSceneRoot;  // flags: CPF_BlueprintVisible, CPF_InstancedReference, CPF_NonTransactional
    UObject* CallFunc_GetPlayerPawn_ReturnValue;  // flags: CPF_None
    UObject* CallFunc_GetPlayerPawn_ReturnValue1;  // flags: CPF_None
    UObject* K2Node_DynamicCast_AsDoor_Base;  // flags: CPF_None
    UObject* K2Node_DynamicCast_AsGarage_Door_Base;  // flags: CPF_None
    UObject* K2Node_DynamicCast_AsPlayer_Character_BP;  // flags: CPF_None
    UObject* K2Node_DynamicCast_AsPlayer_Character_BP1;  // flags: CPF_None
    UObject* lockMainModel;  // flags: CPF_BlueprintVisible, CPF_InstancedReference, CPF_NonTransactional
    UObject* lockRotator;  // flags: CPF_BlueprintVisible, CPF_InstancedReference, CPF_NonTransactional
    UObject* parentWidget;  // flags: CPF_Edit, CPF_BlueprintVisible, CPF_DisableEditOnInstance, CPF_InstancedReference
    UObject* PointLight;  // flags: CPF_BlueprintVisible, CPF_InstancedReference, CPF_NonTransactional
    UObject* screenCapture;  // flags: CPF_Edit, CPF_BlueprintVisible, CPF_DisableEditOnTemplate
    UObject* screwDriver;  // flags: CPF_BlueprintVisible, CPF_InstancedReference, CPF_NonTransactional
    FStructName CallFunc_K2_SetRelativeLocation_SweepHitResult;  // Struct name not in reflection record; flags: CPF_ContainsInstancedReference
    FStructName CallFunc_K2_SetRelativeRotation_SweepHitResult;  // Struct name not in reflection record; flags: CPF_ContainsInstancedReference
    FStructName CallFunc_K2_SetRelativeRotation_SweepHitResult1;  // Struct name not in reflection record; flags: CPF_ContainsInstancedReference
    FStructName CallFunc_MakeRotator_ReturnValue;  // Struct name not in reflection record; flags: CPF_None
    FStructName CallFunc_MakeRotator_ReturnValue1;  // Struct name not in reflection record; flags: CPF_None
    FStructName CallFunc_MakeVector_ReturnValue;  // Struct name not in reflection record; flags: CPF_None
};
