// address: 0x14048ff20
// name: Unknown_14048ff20
// attempt: 37 of 873 bytes right, 29 of 242 instructions match
// uses: ArrayResizeGrow_1402ff4a0 = 0x1402ff4a0
// uses: MapMoveAssign_140398b40 = 0x140398b40
// uses: MapAdd_14045b750 = 0x14045b750
// uses: MapAdd_14043d5f0 = 0x14043d5f0
// uses: ResizeSetElements = 0x140246e60
// uses: ResizeBitArray = 0x140245dd0
// uses: Unknown_14027e480 = 0x14027e480
// uses: FMemoryFree = 0x1404ec100
#include "core.h"

struct FElement
{
    int32 Key;
    int32 Value;
    int32 HashNextId;
    int32 HashIndex;
};

struct FMap
{
    FElement* Elements;
    int32 Num;
    int32 Max;
    uint32 InlineBits[4];
    uint32* SecondaryBits;
    int32 NumBits;
    int32 MaxBits;
    int32 FirstFreeIndex;
    int32 NumFreeIndices;
    int32 InlineHash[2];
    int32* Hash;
    int32 HashSize;
};

struct FPair
{
    const int32* Key;
    const int32* Value;
};

struct FOwner
{
    FMap indices;               // 0x00
    TArray<FMap> maps;          // 0x50
    uint8 unknown_060[0x50];
    TArray<uint8> flags;        // 0xb0
};

void ArrayResizeGrow_1402ff4a0(TArray<FMap>* list, int32 oldNum);
void MapMoveAssign_140398b40(FMap* to, FMap* from);
void MapAdd_14045b750(FMap* map, int32* outId, const FPair& pair, bool* wasThere);
void MapAdd_14043d5f0(FMap* map, int32* outId, const FPair& pair, bool* wasThere);
void ResizeSetElements(FMap* map, int32 size);
void ResizeBitArray(void* bits, int32 size);
void Unknown_14027e480(TArray<uint8>* list, int32 oldNum);
void FMemoryFree(void* ptr);

static __forceinline void Init(FMap& m)
{
    m.Elements = nullptr;
    m.Num = 0;
    m.Max = 0;
    m.SecondaryBits = nullptr;
    m.NumBits = 0;
    m.MaxBits = 0;
    m.NumFreeIndices = 0;
    m.FirstFreeIndex = -1;
    m.Hash = nullptr;
    m.HashSize = 0;
}

struct FSetElementId
{
    int32 Index;
};

static __forceinline const int32* Buckets(const FMap& map)
{
    uint64 inlineMask = 0ull - (uint64)(!map.Hash);
    int32* hashPtr = map.Hash;
    return (const int32*)((uint64)hashPtr | (inlineMask & (uint64)map.InlineHash));
}

static __forceinline FSetElementId FindId(const FMap& map, int32 key)
{
    if (map.NumFreeIndices != map.Num)
    {
        for (int32 id = Buckets(map)[(size_t)key & ((int64)map.HashSize - 1)]; id != -1; id = map.Elements[id].HashNextId)
        {
            if (map.Elements[id].Key == key)
                return FSetElementId{ id };
        }
    }
    return FSetElementId{ -1 };
}

static __forceinline int32* Find(const FMap& map, int32 key)
{
    FSetElementId id = FindId(map, key);
    FElement* element = id.Index != -1 ? &map.Elements[id.Index] : nullptr;
    return element ? &element->Value : nullptr;
}

void Unknown_14048ff20(FOwner* self, int32 first, int32 second, bool flag)
{
    if (FindId(self->indices, first).Index == -1)
    {
        int32 index = self->maps.Num;
        FMap empty;
        Init(empty);
        empty.InlineBits[0] = empty.InlineBits[1] = empty.InlineBits[2] = empty.InlineBits[3] = 0;
        self->maps.Num = index + 1;
        if (self->maps.Num > self->maps.Max)
            ArrayResizeGrow_1402ff4a0(&self->maps, index);
        FMap& added = self->maps.Data[index];
        Init(added);
        MapMoveAssign_140398b40(&added, &empty);
        int32 id;
        MapAdd_14045b750(&self->indices, &id, FPair{ &first, &index }, nullptr);

        if (empty.Hash) FMemoryFree(empty.Hash);
        empty.HashSize = 0;
        empty.Num = 0;
        if (empty.Max != 0)
            ResizeSetElements(&empty, 0);
        empty.FirstFreeIndex = -1;
        empty.NumFreeIndices = 0;
        empty.NumBits = 0;
        if (empty.MaxBits != 0)
        {
            empty.MaxBits = 0;
            ResizeBitArray(empty.InlineBits, 0);
        }
        if (empty.SecondaryBits) FMemoryFree(empty.SecondaryBits);
        if (empty.Elements) FMemoryFree(empty.Elements);
    }

    FMap& inner = self->maps.Data[*Find(self->indices, first)];
    if (FindId(inner, second).Index == -1)
    {
        int32 index = self->flags.Num++;
        if (self->flags.Num > self->flags.Max)
            Unknown_14027e480(&self->flags, index);
        self->flags.Data[index] = flag;
        int32 id;
        MapAdd_14043d5f0(&inner, &id, FPair{ &second, &index }, nullptr);
        self->flags.Data[index] = flag;
    }
    else
    {
        self->flags.Data[*Find(inner, second)] = flag;
    }
}
