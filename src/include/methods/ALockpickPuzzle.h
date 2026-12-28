// Methods of ALockpickPuzzle, declared here as people solve them. Included inside the class.
    bool HasBoobyPinBroke();
    bool IsUnlocked();
    float GetBobbyPinAngle();
    float GetBobbyPinHealth();
    float GetScrewDriverAngle();
    float GetCurrentResistance();
    void ResetPuzzle(bool generateNew);
    float GetDifficultyMeta(int32 metaIndex);
    bool IsScrewDriverInUnlockZone();
    void PushMouseInput(float delta);
    bool IsBobbyPinInUnlockZone();
    void RandomizeShake();
    void BeginPlay();
    void ActionButtonPressed();
    void ActionButtonReleased();
    void EndTakingDamage();
    void UnlockedDone();
