// Methods of UHumanoidComponent, declared here as people solve them. Included inside the class.
    float GetAddictionLevel(class AActiveSubstance* substance);
    float GetToleranceLevel(class AActiveSubstance* substance);
    float GetToleranceFactorIn(class AActiveSubstance* substance, float value);
    float GetToleranceFactor(class AActiveSubstance* substance);
    void SetToleranceLevel(class AActiveSubstance* substance, float level);
    void SetAddictionLevel(class AActiveSubstance* substance, float level);
    float GetAddictionFactor(class AActiveSubstance* substance);
    void NoticeDrugTook(class AActiveSubstance* drug, class AActiveSubstance* factors, float mass);
