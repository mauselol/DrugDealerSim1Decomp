// Methods of ATrainControllerCode, declared here as people solve them. Included inside the class.
    float calcTotalFrictionForce();
    float calcSegmentDistanceToLeader(int32 segmentIndex);
    float initOnWorld();
    void calcSingleSegment(class ATrainRealSegment* segment);
    void calcTotalWeigthAndPower();
    void SpawnTrainSegments();
    void Tick(float DeltaTime);
