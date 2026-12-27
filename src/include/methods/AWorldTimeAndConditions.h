// Methods of AWorldTimeAndConditions, declared here as people solve them. Included inside the class.
    float GetCurrentFloatMinute();
    bool GetInitiationState();
    void SetUltraSkyInit();
    bool IsUltraSkyInited();
    void MarkNewLoad();
    class UAirComponent* getBasicAirProfile();
    float GetCurrentFloatHour();
    void GetCurrentShadowSettings(bool& sunShadows, bool& moonShadows);
    void Init();
    void RecoverDataSnapshot(bool nativeRecover);
