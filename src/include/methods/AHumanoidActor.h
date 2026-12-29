// Methods of AHumanoidActor, declared here as people solve them. Included inside the class.
    void SetTestInt(int32 newVal);
    int32 GetTestInt();
    void RestoreDataSnapshot();
    void SaveDataSnapshot();
    void NoticeDrugTook(class ATriggeredDrugEffect* effect, class AActiveSubstance* substance, float mass);
    float GetAddictionDataLevel(int32 index, float level);
    float GetToleranceDataLevel(int32 index, float level);
    float GetAddictionDataInFactor(int32 index, float value, float unused);
    float GetToleranceDataFactor(int32 index, float time);
    float GetToleranceDataInFactor(int32 index, float value, float unused);
    float GetCurrentConcentration(int32 index);
    float GetAddictionDataFactor(int32 index, float time);
    bool IsSubstanceEffective(int32 index);
    bool IsSubstanceBeingAbsorbed(int32 index, float time);
    void CalcSubstanceFactors(float deltaTime);
