// Methods of UShiroBlueprint, declared here as people solve them. Included inside the class.
    static float FastProportions(float minTargetRange, float maxTargetRange, float workValue, bool unboundBounds,
                                 float minBaseRange, float maxBaseRange);
    static int32 shiroFunc(int32 value);
    static int32 shiroFunc2(int32 value);
    static void CheckPrice(float offeredPrice, float basePrice, float factor, bool useBonus, bool& outAccepted,
                           bool& outFullAccept, float markup, float factorScale, float bonus);
    static float extrapolateTest(float unusedA, float unusedB, float value);
    static class UNextSingleton* GetSingleton();
    static class ASubstancesAndEffects* GetSAE();
    static class AWorldTimeAndConditions* GetWTAC();
    static bool CanSaveDependedInstancesInit();
    static void testReferences(float& a, float& b, float& c, float& d);
    static int32 WeightedArrayRand(TArray<float>& values);
    static void SimpleGrid(float spacingX, float spacingY, int32 width, int32 index, float& x, float& y);
    static void calculateSky(int32 day, int32 hour, int32 minute, bool& outIsDay, float& outSunAngle, float& outTwilight,
                             float& outIntensity, bool& outFlag, float& outMicroseconds);
