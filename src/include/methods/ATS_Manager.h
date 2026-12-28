// Methods of ATS_Manager, declared here as people solve them. Included inside the class.
    void CountParallelExecutionTest();
    bool IsTunnelSystemBeeingRaided();
    void SetDebDigFactor(float factor);
    float GetRaidSpeedSeek(int32 depth);
    float GetCurrentGameTime();
    void AfterRaidRelease();
    void OnAfterRaidRelease(int32 connectionLoss, int32 entrancesLoss, int32 upgradeLoss);
    void RecalcProgressReports();
    float GetConnectionMeterRate(int32 connectionIndex);
    int32 GetEntrenceInnerIndexByActor(class ATS_TunnelEntrence* const& entranceActor);
    void LogRaidAction(float timestamp, int32 typeIndex, int32 indexA, int32 indexB, float adtValue);
    int32 ReserveAndGetNextActorIndex();
    void GlobalRaidStart(int32 entranceIndex, int32 raidLevel, float raidTime);
    void StartDEARaid(int32 entranceIndex, int32 seekDeep, float raidTime);
    bool ValidateActorIndex(int32 actorIndex);
    int32 TranslateActorToDataIndex(int32 actorIndex);
    void PrintRaidMessage(int32 messageType, int32 unused, const FString& nameA, const FString& nameB);
    void ConnectionRaided(int32 connectionIndex, float startTime, float gameTime, int32 depth);
