// Methods of ABU_ManagerActor, declared here as people solve them. Included inside the class.
    int32 GetMainLineUpgradeLevel();
    void RefreshBuildingObjects();
    bool UpgradeBought(int32 level, struct FString* name);
    void GetAllUpgradeLines(TArray<class ABU_UpgradeLineActor*>& lines);
    void BeginPlay();
    void PrepareDataForUse();
    void UserSawUpgrades();
    bool GetUnseenData(TArray<struct Unknown_1404635b0_Type>* outData);
