// Methods of ASubstancesAndEffects, declared here as people solve them. Included inside the class.
    class AActiveSubstance* GetSubstanceByIndex(int32 index);
    float GetSubstanceGenericData(int32 substanceIndex, int32 dataType, float defaultValue);
    void DoBasicEffectTick(class ATriggeredDrugEffect*& effect, float deltaTime);
    void NoticeDrugTook(class ATriggeredDrugEffect* effect, class AActiveSubstance* substance, float mass);
    void ClassInit();
    void GetTriggeredEffectsByIndex(int32 index, struct FTriggeredEffectSet& effects);
    void CheckEffectTriggers(struct FTriggeredEffectSet& effects, int32 index);
    bool CheckForSubstanceEffects(int32 index);
    void GetSubstanceEffects(class AActiveSubstance* substance, struct FTriggeredEffectSet& effects);
    void ManageLaunchList(struct FTriggeredEffectSet& launchList, float launchTime);
    void MergeWithWorld(class UWorld*& world);
    void Tick(float DeltaTime);
