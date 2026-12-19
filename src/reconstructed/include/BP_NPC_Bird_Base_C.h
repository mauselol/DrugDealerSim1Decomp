#pragma once
// src: reflection C:\dds-root\dds-decomp\inventory\reflection.jsonl
// Class: BP_NPC_Bird_Base_C  (source: BP_NPC_Bird_Base.json; super index: -8; reflection properties: 62)
// Functions (reflection): ExecuteUbergraph_BP_NPC_Bird_Base, SetMovementTo_Walking, SetMovementTo_Flying, BndEvt__CapsuleComponent_K2Node_ComponentBoundEvent_12_ComponentHitSignature__DelegateSignature, ReceiveTick, ReceiveAnyDamage, UserConstructionScript

#include <cstdint>

class UObject;
class FName;
struct FStructName;  // placeholder: struct name not in reflection record

struct BP_NPC_Bird_Base_C_Props {
    FStructName UberGraphFrame;  // Struct name not in reflection record; flags: CPF_Transient, CPF_DuplicateTransient
    bool BeginLevel_Flying;  // flags: CPF_Edit, CPF_BlueprintVisible; reflection name: 'BeginLevel_Flying?'
    bool BeginLevel_Perched;  // flags: CPF_Edit, CPF_BlueprintVisible; reflection name: 'BeginLevel_Perched?'
    bool BeginLevel_Walking;  // flags: CPF_Edit, CPF_BlueprintVisible; reflection name: 'BeginLevel_Walking?'
    bool CanThisBirdFly;  // flags: CPF_Edit, CPF_BlueprintVisible; reflection name: 'CanThisBirdFly?'
    bool CanThisBirdPerch;  // flags: CPF_Edit, CPF_BlueprintVisible; reflection name: 'CanThisBirdPerch?'
    bool ChaseTheEnemy;  // flags: CPF_Edit, CPF_BlueprintVisible; reflection name: 'ChaseTheEnemy?'
    bool DoADownTrace;  // flags: CPF_Edit, CPF_BlueprintVisible; reflection name: 'DoADownTrace?'
    bool DoIFearEnemies;  // flags: CPF_Edit, CPF_BlueprintVisible; reflection name: 'DoIFearEnemies?'
    UObject* FeatherParticle_Walking;  // flags: CPF_BlueprintVisible, CPF_InstancedReference, CPF_NonTransactional
    int32_t EntryPoint;  // flags: CPF_BlueprintVisible, CPF_BlueprintReadOnly, CPF_Parm
    bool CallFunc_EqualEqual_ObjectObject_ReturnValue;  // flags: CPF_None
    bool CallFunc_GetValueAsBool_ReturnValue;  // flags: CPF_None
    bool CallFunc_IsFlying_ReturnValue;  // flags: CPF_None
    bool CallFunc_LessEqual_FloatFloat_ReturnValue;  // flags: CPF_None
    bool FlyAwayFromEnemies;  // flags: CPF_Edit, CPF_BlueprintVisible; reflection name: 'FlyAwayFromEnemies?'
    bool ShouldIAttackEnemies;  // flags: CPF_Edit, CPF_BlueprintVisible; reflection name: 'ShouldIAttackEnemies?'
    bool StayInSky;  // flags: CPF_Edit, CPF_BlueprintVisible; reflection name: 'StayInSky?'
    float DownTraceDistance;  // flags: CPF_Edit, CPF_BlueprintVisible
    float CallFunc_Add_FloatFloat_ReturnValue;  // flags: CPF_None
    float CallFunc_FMax_ReturnValue;  // flags: CPF_None
    float CallFunc_Subtract_FloatFloat_ReturnValue;  // flags: CPF_None
    float K2Node_Event_Damage;  // flags: CPF_None
    float K2Node_Event_DeltaSeconds;  // flags: CPF_None
    float FlyingSpeed;  // flags: CPF_Edit, CPF_BlueprintVisible, CPF_DisableEditOnInstance
    float FlyingTurnSpeed;  // flags: CPF_Edit, CPF_BlueprintVisible
    float FlySpeed_Max;  // flags: CPF_Edit, CPF_BlueprintVisible
    float FlySpeed_Min;  // flags: CPF_Edit, CPF_BlueprintVisible
    float GroundSpeed_Max;  // flags: CPF_Edit, CPF_BlueprintVisible
    float GroundSpeed_Min;  // flags: CPF_Edit, CPF_BlueprintVisible
    UObject* HitComponent;  // flags: CPF_BlueprintVisible, CPF_BlueprintReadOnly, CPF_Parm, CPF_InstancedReference
    float DeltaSeconds;  // flags: CPF_BlueprintVisible, CPF_BlueprintReadOnly, CPF_Parm
    float Damage;  // flags: CPF_BlueprintVisible, CPF_BlueprintReadOnly, CPF_Parm
    float VerticleThrustAmount;  // flags: CPF_Edit, CPF_BlueprintVisible, CPF_DisableEditOnInstance
    FName BBKey_AreWeFlying;  // flags: CPF_Edit, CPF_BlueprintVisible, CPF_DisableEditOnInstance; reflection name: 'BBKey_AreWeFlying?'
    FName BBKey_AreWePerched;  // flags: CPF_Edit, CPF_BlueprintVisible, CPF_DisableEditOnInstance; reflection name: 'BBKey_AreWePerched?'
    FName BBKey_AreWeWalking;  // flags: CPF_Edit, CPF_BlueprintVisible, CPF_DisableEditOnInstance; reflection name: 'BBKey_AreWeWalking?'
    FName BBKey_IsLookingForPerch;  // flags: CPF_Edit, CPF_BlueprintVisible, CPF_DisableEditOnInstance; reflection name: 'BBKey_IsLookingForPerch?'
    FName BBKey_TimeToLand;  // flags: CPF_Edit, CPF_BlueprintVisible, CPF_DisableEditOnInstance; reflection name: 'BBKey_TimeToLand?'
    UObject* OtherActor;  // flags: CPF_BlueprintVisible, CPF_BlueprintReadOnly, CPF_Parm
    UObject* OtherComp;  // flags: CPF_BlueprintVisible, CPF_BlueprintReadOnly, CPF_Parm, CPF_InstancedReference
    UObject* CallFunc_GetAIController_ReturnValue;  // flags: CPF_None
    UObject* CallFunc_GetBlackboard_ReturnValue;  // flags: CPF_InstancedReference
    UObject* CallFunc_GetBlackboard_ReturnValue1;  // flags: CPF_InstancedReference
    UObject* K2Node_ComponentBoundEvent_HitComponent;  // flags: CPF_InstancedReference
    UObject* K2Node_ComponentBoundEvent_OtherActor;  // flags: CPF_None
    UObject* K2Node_ComponentBoundEvent_OtherComp;  // flags: CPF_InstancedReference
    UObject* K2Node_Event_DamageCauser;  // flags: CPF_None
    UObject* K2Node_Event_DamageType;  // flags: CPF_ConstParm
    UObject* K2Node_Event_InstigatedBy;  // flags: CPF_None
    UObject* Feather_Particle_Flying;  // flags: CPF_BlueprintVisible, CPF_InstancedReference, CPF_NonTransactional
    UObject* FollowCamera;  // flags: CPF_BlueprintVisible, CPF_InstancedReference, CPF_NonTransactional
    UObject* HealthBar;  // flags: CPF_Edit, CPF_BlueprintVisible, CPF_DisableEditOnInstance, CPF_InstancedReference
    UObject* DamageCauser;  // flags: CPF_BlueprintVisible, CPF_BlueprintReadOnly, CPF_Parm
    UObject* DamageType;  // flags: CPF_ConstParm, CPF_BlueprintVisible, CPF_BlueprintReadOnly, CPF_Parm
    UObject* InstigatedBy;  // flags: CPF_BlueprintVisible, CPF_BlueprintReadOnly, CPF_Parm
    UObject* RunAwayPoint;  // flags: CPF_BlueprintVisible, CPF_InstancedReference, CPF_NonTransactional
    UObject* SpringArm;  // flags: CPF_BlueprintVisible, CPF_InstancedReference, CPF_NonTransactional
    FStructName Hit;  // Struct name not in reflection record; flags: CPF_ConstParm, CPF_BlueprintVisible, CPF_BlueprintReadOnly, CPF_Parm, CPF_OutParm, CPF_ReferenceParm, CPF_ContainsInstancedReference
    FStructName NormalImpulse;  // Struct name not in reflection record; flags: CPF_BlueprintVisible, CPF_BlueprintReadOnly, CPF_Parm
    FStructName K2Node_ComponentBoundEvent_Hit;  // Struct name not in reflection record; flags: CPF_ConstParm, CPF_ContainsInstancedReference
    FStructName K2Node_ComponentBoundEvent_NormalImpulse;  // Struct name not in reflection record; flags: CPF_None
};
