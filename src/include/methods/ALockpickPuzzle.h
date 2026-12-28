// Methods of ALockpickPuzzle, declared here as people solve them. Included inside the class.
    bool HasBoobyPinBroke();
    bool IsUnlocked();
    float GetBobbyPinAngle();
    float GetBobbyPinHealth();
    float GetScrewDriverAngle();
    float GetCurrentResistance();
    void ResetPuzzle(bool generateNew);
    float GetDifficultyMeta(int32 metaIndex);
    bool IsBobbyPinInUnlockZone();
    bool IsScrewDriverInUnlockZone();
    void PushMouseInput(float delta);
