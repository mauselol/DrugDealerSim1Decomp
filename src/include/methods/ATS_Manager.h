// Methods of ATS_Manager, declared here as people solve them. Included inside the class.
    void CountParallelExecutionTest();
    bool IsTunnelSystemBeeingRaided();
    void SetDebDigFactor(float factor);
    float GetRaidSpeedSeek(int32 depth);
    float GetCurrentGameTime();
    void AfterRaidRelease();
    void OnAfterRaidRelease(int32 connectionLoss, int32 entrancesLoss, int32 upgradeLoss);
    void RecalcProgressReports();
