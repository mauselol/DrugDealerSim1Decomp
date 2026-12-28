// Methods of UCepWeatherComponent, declared here as people solve them. Included inside the class.
    float YearPassed();
    int32 NextYearDay(int32 day, int32 step);
    bool SetupRain(int32 dayIndex, float duration, float density);
    int32 YearDay();
    void init();
    void InitIfReady();
    float Unknown_140478580(int32 day, int32 type, float progress);
    void Unknown_14047e110(class UDayConditionsLogger_UE* logger, class UDayConditionsLogger_UE* nextLogger, int32 column, int32 index);
    void RecoverDataSnapshot();
    void SaveDataSnapshot();
    void Unknown_14048e7d0(int32 day);
