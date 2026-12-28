// address: 0x14047e8d0
// name: Unknown_14047e8d0
// attempt: 45 of 832 bytes right, 23 of 201 instructions match
// uses: FNameToString = 0x1405cb260
// uses: StrihashDeprecated = 0x14023a210
// uses: FCString_Stricmp = 0x1402e0990
// uses: FStringEquals = 0x1404c2a40
// uses: MapAdd_140296b20 = 0x140296b20
// uses: ZeroVector = 0x142ddaac0
// uses: VectorArrayResizeGrow = 0x1402cfe40
// uses: Unknown_14189e9c0 = 0x14189e9c0
// uses: Unknown_1402ff420 = 0x1402ff420
// uses: FMemoryFree = 0x1404ec100
#include "core.h"

struct FSetElementId
{
    int32 Index;
};

struct FElement
{
    FString Key;
    int32 Value;
    int32 Pad;
    int32 HashNextId;
    int32 HashIndex;
};

struct FMap
{
    FElement* Elements;
    int32 Num;
    uint8 unknown_00c[0x28];
    int32 NumFreeIndices;
    int32 InlineHash[2];
    int32* Hash;
    int32 HashSize;
};

struct FVec
{
    float X, Y, Z;
};

struct FPair
{
    const FString* Key;
    const int32* Value;
};

struct FList
{
    TArray<FString> names;          // 0x00
    FMap ids;                       // 0x10
    TArray<void*> others;           // 0x60
    TArray<void*> matching;         // 0x70
    TArray<FVec> positions;         // 0x80
    int32 nextId;                   // 0x90
    uint8 split;                    // 0x94
    double minX, minY, minZ;        // 0x98
    double maxX, maxY, maxZ;        // 0xb0
};

void FNameToString(const FName* name, FString* outString);
int32 StrihashDeprecated(const wchar_t* text);
int32 FCString_Stricmp(const wchar_t* a, const wchar_t* b);
bool FStringEquals(const FString& a, const FString& b, int32 mode);
void MapAdd_140296b20(FMap* map, FSetElementId* outId, const FPair& pair, bool* wasThere);
void VectorArrayResizeGrow(TArray<FVec>* list, int32 oldNum);
uint8* Unknown_14189e9c0();
void Unknown_1402ff420(TArray<void*>* list, int32 oldNum);
void FMemoryFree(void* ptr);
extern FVec ZeroVector;

static __forceinline const wchar_t* Chars(const FString& text)
{
    return text.Text.Num ? text.Text.Data : L"";
}

static __forceinline bool Contains(const FMap& map, const FString& key)
{
    if (map.Num != map.NumFreeIndices)
    {
        int32 hash = StrihashDeprecated(Chars(key));
        const int32* buckets = map.Hash ? map.Hash : map.InlineHash;
        for (int32 id = buckets[(size_t)hash & ((int64)map.HashSize - 1)]; id != -1; id = map.Elements[id].HashNextId)
        {
            if (FCString_Stricmp(Chars(map.Elements[id].Key), Chars(key)) == 0)
                return true;
        }
    }
    return false;
}

static __forceinline FVec Location(uint8* actor)
{
    uint8* root = *(uint8**)(actor + 0x158);
    return root ? *(FVec*)(root + 0x190) : ZeroVector;
}

static __forceinline void Push(TArray<void*>& list, void* value)
{
    int32 index = list.Num++;
    if (list.Num > list.Max)
        Unknown_1402ff420(&list, index);
    list.Data[index] = value;
}

static __forceinline void AddPosition(TArray<FVec>& list, const FVec& value)
{
    int32 index = list.Num++;
    if (list.Num > list.Max)
        VectorArrayResizeGrow(&list, index);
    list.Data[index] = value;
}

void Unknown_14047e8d0(FList* self, uint8* actor)
{
    FName name = *(FName*)(actor + 0x18);
    FString text;
    FNameToString(&name, &text);
    if (!Contains(self->ids, text))
    {
        bool found = false;
        for (int32 i = 0; i < self->names.Num; ++i)
        {
            if (FStringEquals(text, self->names.Data[i], 1) == true)
                found = true;
        }
        if (found != true)
        {
            int32 id = self->nextId;
            self->nextId = id + 1;
            FSetElementId added;
            MapAdd_140296b20(&self->ids, &added, FPair{ &text, &id }, nullptr);

            const FVec& location = Location(actor);
            FVec position = location;
            AddPosition(self->positions, location);

            if (self->split == 1)
            {
                uint8* type = Unknown_14189e9c0();
                int32 depth = *(int32*)(type + 0x88 + 8);
                uint8* cls = *(uint8**)(actor + 0x10);
                bool isType = depth <= *(int32*)(cls + 0x90) && (*(uint8***)(cls + 0x88))[depth] == type + 0x88;
                Push(self->matching, isType ? actor : nullptr);
            }
            else
            {
                Push(self->others, actor);
            }

            if (position.X < self->minX) self->minX = position.X;
            if (position.Y < self->minY) self->minY = position.Y;
            if (position.Z < self->minZ) self->minZ = position.Z;
            if (position.X > self->maxX) self->maxX = position.X;
            if (position.Y > self->maxY) self->maxY = position.Y;
            if (position.Z > self->maxZ) self->maxZ = position.Z;
        }
    }
    if (text.Text.Data)
        FMemoryFree(text.Text.Data);
}
