// Methods of ATriggeredDrugEffect, declared here as people solve them. Included inside the class.
    void PureEffectInit();
    void ValidatePTRS();
    void OnPureEffectInit();
    float GetCurrentDayTime();
    void EffectTick(float deltaTime);
    void NoticeEffectEnd(float time);
    void InitInnerClass();
    void PureEffectEnd();
    void OnPureEffectEnd();
    bool CheckTrigger(class AHumanoidActor* healthObject, float time);
