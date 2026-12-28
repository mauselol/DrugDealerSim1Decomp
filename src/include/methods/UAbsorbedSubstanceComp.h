// Methods of UAbsorbedSubstanceComp, declared here as people solve them. Included inside the class.
    float GetQualityFactor();
    void DeepCopyPerception(class UEB_Perception* source);
    void DeepCopyHealth(class UEB_BodyHealth* source);
    void DeepCopyBrainFuncs(class UEB_BrainFunctions* source);
    void DeepCopyPhysical(class UEB_Physical* source);
    void DeepCopySpirit(class UEB_Spirit* source);
    void DeepCopyBaseF(class UEB_BaseFactors* source);
    float GetAbsorbedAmunt(float time);
    void MergeHealthImpact(class UEB_BodyHealth* source, class ASubstancesAndEffects* sae, float factor);
    void MergeSpiritImpact(class UEB_Spirit* source, class ASubstancesAndEffects* sae, float factor);
    void MergeBrainFuncsImpact(class UEB_BrainFunctions* source, class ASubstancesAndEffects* sae, float factor);
