// Methods of UDayConditionsLogger_UE, declared here as people solve them. Included inside the class.
    bool IsInCommitMode();
    int32 GetValuesLength();
    float GetValueByIndex(int32 index);
    int32 SeekIndex(float hour);
    void SetValueByHour(float hour, float value);
    void SetValueByIndex(int32 index, float value);
    float GetValueByHour(float hour, bool interpolate);
    void ClassInit();
