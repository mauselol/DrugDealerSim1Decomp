// Methods of UAbsorbedSubstance, declared here as people solve them. Included inside the class.
    float GetQualityFactor();
    float GetFirstPowerMomentTime();
    float GetAbsorbedAmunt(float time);
    float GetCurrentConcentration(float currentTime);
    void DeepCopyPerception(class UEB_Perception* source);
    void DeepCopyBaseF(class UEB_BaseFactors* source);
    void DeepCopyPhysical(class UEB_Physical* source);
    void DeepCopyHealth(class UEB_BodyHealth* source);
    void DeepCopySpirit(class UEB_Spirit* source);
    float GetPurityFactor();
    float GetDecompositedAmunt(float time);
    float GetExcretedAmount(float time);
    void DeepCopyBrainFuncs(class UEB_BrainFunctions* source);
    void CalcInjection(class AHumanoidActor* actor, float time);
    void InitFactorHandler();
