// address: 0x140465ef0
// name: ASubstancesAndEffects_Destructor
// uses: DestroyEffectSetElements = 0x140465c80
// uses: FMemoryFree = 0x1404ec100
// uses: Unknown_1402b1ce0 = 0x1402b1ce0
#include "core.h"

struct EffectSet
{
    uint8 Elements[0x38];
    int32 InlineHash;
    int32* Hash;
    int32 HashSize;
};

void DestroyEffectSetElements(void* elements);
void FMemoryFree(void* ptr);
void Unknown_1402b1ce0(void* self);

static inline void ClearEffectSet(EffectSet* set)
{
    *(volatile int32*)&set->HashSize = 0;
    int32* hash = *(int32* volatile*)&set->Hash;
    if (hash)
        FMemoryFree(hash);
    DestroyEffectSetElements(set->Elements);
}

void ASubstancesAndEffects_Destructor(void* self)
{
    uint8* raw = reinterpret_cast<uint8*>(self);
    ClearEffectSet(reinterpret_cast<EffectSet*>(raw + 0x7b8));
    ClearEffectSet(reinterpret_cast<EffectSet*>(raw + 0x758));
    ClearEffectSet(reinterpret_cast<EffectSet*>(raw + 0x6f8));
    ClearEffectSet(reinterpret_cast<EffectSet*>(raw + 0x698));
    ClearEffectSet(reinterpret_cast<EffectSet*>(raw + 0x638));
    ClearEffectSet(reinterpret_cast<EffectSet*>(raw + 0x5d8));
    ClearEffectSet(reinterpret_cast<EffectSet*>(raw + 0x578));
    ClearEffectSet(reinterpret_cast<EffectSet*>(raw + 0x518));
    ClearEffectSet(reinterpret_cast<EffectSet*>(raw + 0x4b8));
    ClearEffectSet(reinterpret_cast<EffectSet*>(raw + 0x458));
    ClearEffectSet(reinterpret_cast<EffectSet*>(raw + 0x3f8));
    ClearEffectSet(reinterpret_cast<EffectSet*>(raw + 0x390));
    ClearEffectSet(reinterpret_cast<EffectSet*>(raw + 0x338));
    Unknown_1402b1ce0(self);
}
