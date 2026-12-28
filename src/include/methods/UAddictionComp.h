// Methods of UAddictionComp, declared here as people solve them. Included inside the class.
    float GetDataLevel(int32 index, float level);
    void AddData(int32 index, float startTime, float unused, float decayTime, float sustainTime);
    void ResetData();
    void StoreSaveData(TArray<float>* saveData);
    void LoadSaveData(TArray<float>& saveData);
