// Methods of AWorldTimeAndConditions, declared here as people solve them. Included inside the class.
    float GetCurrentFloatMinute();
    bool GetInitiationState();
    void SetUltraSkyInit();
    bool IsUltraSkyInited();
    void MarkNewLoad();
    class UAirComponent* getBasicAirProfile();
    float GetCalcSunDistFactor(float value);
    float GetCurrentFloatDay();
    int32 GetCurrentIntDay();
    int32 GetCurrentIntHour();
    int32 GetCurrentIntMinute();
    int32 GetCurrentIntSeconds();
    float GetCurrentStarsIntensity();
    float GetCurrentFloatHour();
    void GetCurrentShadowSettings(bool& sunShadows, bool& moonShadows);
    void Init();
    void RecoverDataSnapshot(bool nativeRecover);
