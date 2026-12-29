// Methods of UEB_Physical, declared here as people solve them. Included inside the class.
    void SetClassBasics();
    void InitAsMinClamp();
    void InitAsMaxClamp();
    void StoreSelfData(TArray<float>& data, int32 startIndex);
    void RestoreFromData(TArray<float>& data, int32 index);
