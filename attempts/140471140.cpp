// address: 0x140471140
// name: Unknown_140471140
// attempt: 115 of 1281 bytes right, 157 of 294 instructions match
// uses: TArrayVectorResizeForCopy = 0x1403288a0
// uses: Unknown_140470910 = 0x140470910
// uses: Unknown_140471a50 = 0x140471a50
// uses: Unknown_140474cb0Class::Unknown_140474cb0 = 0x140474cb0
// uses: FMemoryFree = 0x1404ec100
// uses: FMemory_Malloc = 0x1404f6660
// uses: ActorStaticClass = 0x141774da0
// uses: FMemoryMove = 0x141e3e34a
// uses: Unknown_141e3e440 = 0x141e3e440
#include "core.h"
#include <intrin.h>

struct FClassBaseChain { FClassBaseChain** Bases; int32 Depth; };
class UClass { public: uint8 unknown_000[0x88]; FClassBaseChain Chain; };
struct Unknown_140474cb0Item { uint8 unknown_000[0x10]; UClass* Class; };
struct FGridSource
{
    uint8 unknown_000[0x60];
    TArray<Unknown_140474cb0Item*> actors;
    TArray<Unknown_140474cb0Item*> objects;
    TArray<FVector> positions;
    uint8 unknown_090[4];
    bool castToActor;
    double minX, minY, minZ, maxX, maxY, maxZ;
};

struct FGridParams;
struct Unknown_140474cb0Class
{
    TArray<Unknown_140474cb0Item*> items;
    TArray<int32> values;
    int32 count;
    FGridParams* grid;
    void* children[5];
    TArray<int32> unknown_058;
    TArray<bool> flagged, results;
    float startX;
    int32 cellX, cellY;
    float startY;
    uint8 unknown_098[0x18];
    // The caller copies a full FVector into the argument slot.
    bool Unknown_140474cb0(Unknown_140474cb0Item* item, FVector point, int32 value);
};
static_assert(sizeof(Unknown_140474cb0Class) == 0xb0, "layout");
struct FGridParams
{
    bool ready, started;
    int32 count;
    FGridSource** sources;
    uint8 unknown_010[0x10];
    double minX, minY, minZ, maxX, maxY, maxZ;
    double width, height, depth, cellWidth, cellHeight;
    Unknown_140474cb0Class* cells[9][9];
};

void TArrayVectorResizeForCopy(TArray<FVector>*, int32, int32);
void Unknown_140470910(Unknown_140474cb0Class*);
void Unknown_140471a50(Unknown_140474cb0Class*);
void FMemoryFree(void*);
void* FMemory_Malloc(uint64, uint32);
UClass* ActorStaticClass();
void* FMemoryMove(void*, const void*, uint64);
float Unknown_141e3e440(float, float);

static inline int32 CellIndex(float value, float low, float high, float step)
{
    float offset = value - low;
    if (offset >= high - low - step) return 8;
    if (offset == 0.f) return 0;
    float remainder = Unknown_141e3e440(offset, step);
    float index = (offset - remainder) / step;
    uint64 rounded = _mm_cvtss_si32(_mm_set_ss(index + index + 0.5f)) >> 1;
    if (remainder == 0.f) --rounded;
    return rounded;
}

bool Unknown_140471140(FGridParams* grid)
{
    if (!grid->ready)
    {
    grid->started = true;
    if (grid->count > 0)
    {
    for (int32 i = 0; i < grid->count; ++i)
    {
        auto source = grid->sources[i];
        if (source->maxX > grid->maxX) grid->maxX = source->maxX;
        if (grid->maxY < source->maxY) grid->maxY = source->maxY;
        if (source->maxZ > grid->maxZ) grid->maxZ = source->maxZ;
        if (source->minX < grid->minX) grid->minX = source->minX;
        if (source->minY < grid->minY) grid->minY = source->minY;
        if (source->minZ < grid->minZ) grid->minZ = source->minZ;
    }
    grid->width = grid->maxX - grid->minX;
    grid->height = grid->maxY - grid->minY;
    grid->depth = grid->maxZ - grid->minZ;
    grid->cellWidth = grid->width / 9;
    grid->cellHeight = grid->height / 9;
    for (int32 x = 0; x < 9; ++x)
        for (int32 y = 0; y < 9; ++y)
        {
            auto cell = (Unknown_140474cb0Class*)FMemory_Malloc(sizeof(Unknown_140474cb0Class), 0);
            if (cell)
            {
                cell->items = {};
                cell->values = {};
                cell->unknown_058 = {};
                cell->flagged = {};
                cell->results = {};
                Unknown_140470910(cell);
                cell->cellX = x;
                cell->cellY = y;
                cell->startY = (float)y;
                cell->startX = (float)x;
            }
            grid->cells[x][y] = cell;
            cell->grid = grid;
            Unknown_140471a50(grid->cells[x][y]);
        }
    for (int32 i = 0; i < grid->count; ++i)
    {
        auto source = grid->sources[i];
        TArray<FVector> points;
        points.Data = nullptr;
        int32 n = source->positions.Num;
        auto data = source->positions.Data;
        points.Num = n;
        if (n)
        {
            TArrayVectorResizeForCopy(&points, n, 0);
            FMemoryMove(points.Data, data, n * sizeof(FVector));
        }
        else points.Max = 0;
        for (int32 j = 0; j < points.Num; ++j)
        {
            auto& point = points.Data[j];
            int32 x = CellIndex(point.X, (float)grid->minX, (float)grid->maxX, (float)grid->cellWidth);
            int32 y = CellIndex(point.Y, (float)grid->minY, (float)grid->maxY, (float)grid->cellHeight);
            Unknown_140474cb0Item* actor;
            if (source->castToActor)
            {
                actor = source->objects.Data[j];
                if (!actor) continue;
                auto& target = ActorStaticClass()->Chain;
                auto& chain = actor->Class->Chain;
                if (target.Depth > chain.Depth || chain.Bases[target.Depth] != &target) continue;
            }
            else actor = source->actors.Data[j];
            if (actor)
                grid->cells[x][y]->Unknown_140474cb0(actor, point, i);
        }
        if (points.Data) FMemoryFree(points.Data);
    }
    grid->ready = true;
    }
    else
    {
    grid->ready = false;
    return false;
    }
    }
    return true;
}
