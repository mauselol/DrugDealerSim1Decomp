// address: 0x14047c7a0
// name: UNextSingleton::InitSystemsActors
// uses: TArrayWCharResizeGrow = 0x1402380b0
// uses: Unknown_140463c30 = 0x140463c30
// uses: Unknown_140468a80 = 0x140468a80
// uses: FMemoryCopy = 0x1404d4ff0
// uses: FMemory_Malloc = 0x1404f6660
#include "types/UNextSingleton.h"

void TArrayWCharResizeGrow(TArray<wchar_t>* arr, int32 prevNum);
void* FMemoryCopy(void* dst, const void* src, uint64 size);
void* FMemory_Malloc(uint64 count, uint32 alignment);
void Unknown_140468a80(TArray<FString>* arr, FString* value);

struct FSystemActorsGroup
{
    TArray<FString> Names;
    uint8 unknown_010[0x80];
    int32 unknown_090;
    bool unknown_094;
    uint8 unknown_095[0x3b];
    float unknown_0d0;
    uint8 unknown_0d4[0x4];
};

static_assert(sizeof(FSystemActorsGroup) == 0xd8, "layout");

FSystemActorsGroup* Unknown_140463c30(FSystemActorsGroup* self);

static __forceinline FSystemActorsGroup* AllocGroup()
{
    void* mem = FMemory_Malloc(0xd8, 0);
    return mem ? Unknown_140463c30((FSystemActorsGroup*)mem) : nullptr;
}

static __forceinline void AddName(void*& group, const wchar_t* text, int32 len)
{
    FString s;
    s.Text.Data = nullptr;
    s.Text.Num = len;
    s.Text.Max = 0;
    TArrayWCharResizeGrow(&s.Text, 0);
    FMemoryCopy(s.Text.Data, text, (uint64)len * 2);
    Unknown_140468a80(&((FSystemActorsGroup*)group)->Names, &s);
}

void UNextSingleton::InitSystemsActors()
{
    systemsActors_040 = AllocGroup();
    ((FSystemActorsGroup*)systemsActors_040)->unknown_094 = true;
    AddName(systemsActors_040, L"fence", 6);
    AddName(systemsActors_040, L"Fence", 6);
    AddName(systemsActors_040, L"gravestone", 11);
    AddName(systemsActors_040, L"rubble", 7);
    AddName(systemsActors_040, L"Sidewalk", 9);
    AddName(systemsActors_040, L"sidewalk", 9);
    AddName(systemsActors_040, L"slupekBarierka", 15);
    AddName(systemsActors_040, L"SM_Barbed_wire", 15);
    AddName(systemsActors_040, L"SM_barrel", 10);
    AddName(systemsActors_040, L"SM_Bush", 8);
    AddName(systemsActors_040, L"SM_Curtain", 11);
    AddName(systemsActors_040, L"SM_Dumpster", 12);
    AddName(systemsActors_040, L"SM_Concrete", 12);
    AddName(systemsActors_040, L"SM_Fenc", 8);
    AddName(systemsActors_040, L"SM_Garbage_bag", 15);
    AddName(systemsActors_040, L"SM_Glade", 9);
    AddName(systemsActors_040, L"SM_Grass", 9);
    AddName(systemsActors_040, L"SM_gravel", 10);
    AddName(systemsActors_040, L"SM_metal", 9);
    AddName(systemsActors_040, L"SM_Metal", 9);
    AddName(systemsActors_040, L"SM_Pallet", 10);
    AddName(systemsActors_040, L"SM_Pipe", 8);
    AddName(systemsActors_040, L"SM_Rock", 8);
    AddName(systemsActors_040, L"SM_sidewalk", 12);
    AddName(systemsActors_040, L"SM_Trashbag", 12);
    AddName(systemsActors_040, L"SM_Trashcan", 12);
    AddName(systemsActors_040, L"SM_Tree", 8);
    AddName(systemsActors_040, L"SM_vernalGrass", 15);
    AddName(systemsActors_040, L"SM_Wall", 8);
    AddName(systemsActors_040, L"SM_Wheel", 9);
    AddName(systemsActors_040, L"SM_wheel", 9);
    AddName(systemsActors_040, L"SM_wooden_pallet", 17);
    AddName(systemsActors_040, L"Trash_Container", 16);
    AddName(systemsActors_040, L"Tree", 5);
    AddName(systemsActors_040, L"wallConcrete", 13);
    AddName(systemsActors_040, L"warehouseBarier", 16);

    systemsActors_048 = AllocGroup();
    ((FSystemActorsGroup*)systemsActors_048)->unknown_094 = true;
    AddName(systemsActors_048, L"b_blockWalls01", 15);
    AddName(systemsActors_048, L"g_Walls01", 10);
    AddName(systemsActors_048, L"g_Walls02", 10);
    AddName(systemsActors_048, L"SectorB_Wall_Segment", 21);
    AddName(systemsActors_048, L"shopsLongWalls_level", 21);
    AddName(systemsActors_048, L"shopsLongWalls_bottom", 22);

    systemsActors_050 = AllocGroup();
    AddName(systemsActors_050, L"goHomePoint", 12);

    systemsActors_058 = AllocGroup();
    AddName(systemsActors_058, L"policePatrolPoint", 18);
    ((FSystemActorsGroup*)systemsActors_058)->unknown_0d0 = 100.0f;
}
