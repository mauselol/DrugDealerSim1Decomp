// Methods of ABU_UpgradeLineActor, declared here as people solve them. Included inside the class.
    void RefreshDetails();
    void RefreshDetailsAfterLoad();
    void ProcessForLevel(int32 procLevel);
    void AdaptMaxLevel();
    float GetUpgradeCost(int32 level);
    float GetLevelPrice(int32 level);
    int32 NextUpgradeLevel();
    bool IsAvailable();
    bool IsAvailableForUpgrade();
    bool HasAllUpgrades();
    float NextUpgradePrice();
    bool UpgradeToLevel(int32 level);
    int32 GetMaxUpgradeLevel();
